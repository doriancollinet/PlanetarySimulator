//Including the standard libraries
#include <stdio.h>
#include <string.h>

//Including our libraries
#include "raylib.h"
#include "generic_stack.h"

//Including the project files
#include "data_structures.h"
#include "physics.h"
#include "ui.h"
#include "rendering.h"
#include "launcher.h"


//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void) {
    //Initialization
    int screenWidth0 = 1900;
    int screenHeight0 = 1000;
    InitWindow(screenWidth0, screenHeight0, "PlanetarySimulator - Dorian & Séverin");

    //Panels
    ui_launcher_t launcher;
    ui_launcher_init(&launcher);

    ui_adding_panel_t adding_panel;
    ui_adding_panel_init(&adding_panel);

    ui_info_panel_t info_panel;
    ui_info_panel_init(&info_panel);

    //The list of bodies
    generic_list_t bodies;
    generic_list_init(&bodies, NULL, NULL, NULL);


    //Camera
    Camera2D camera = {0};
    body_t* target = NULL;
    camera.target = (Vector2){0, 0}; // What we look at (meters)
    camera.offset = (Vector2){ screenWidth0/2.0f, screenHeight0/2.0f }; // centre of the screen
    float zoom = 1e-9f;
    float zoomSpeed = 1.1f;
    camera.zoom = zoom; // conversion m -> pixels (1e11 -> 100 pixels) : links the physical space to the screen pixels !
    camera.rotation = 0.0f;
    ToggleBorderlessWindowed();
    camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };
    
    //Time parameters
    int target_fps = 144; 
    SetTargetFPS(target_fps); // Set our simulation to try run at defined frames-per-second4
    float physics_accumulator = 0.0f; // Used to decide the simulation speed with a fixed computing step. It stores time for several steps in one frame.
    float trail_accumulator = 0.0f; //Used to manage the trail independently of the speed. It stores time.
    simulation_config_t sim_config = { .multiplier = 100.0f, .physics_step = 8640.0f, .trail_step = 86400.0f, .trail_length = 145, .zoom = 1e-9f };
    double total_time = 0.0;
    Vector2 p0 = ph_momentum(&bodies);
    double E0 = ph_energy(&bodies);
    AppState state = APP_LAUNCHER_MAIN; //designates the current state of the application
    void* previous_state; //Used as a trash because of how pop function works
    generic_stack_t states; //contains stacked states of the simulation
    int stack_size;
    generic_stack_init(&states, NULL, NULL, NULL);
    generic_stack_push(&states, (void*)APP_SIMULATION);
    generic_stack_push(&states, (void*)APP_LAUNCHER_MAIN);
    bool text_hidden = false; // Used to hide/show the text with F3 key
    
    SetExitKey(0); //Disable the default exit key (ESC) so that it can be used as we want.
    //Main simulation loop
    while (!WindowShouldClose()) { // Detect window close button or ESC key (if no panel is open)
        // 1. Handling of states
        //--------------------------------------------------------------------------------------
        //Update current state from the stack
        stack_size = generic_stack_size(&states);
        if (stack_size == 0) {
            break; //stack is empty : simulation has been closed
        }
        state = (AppState)generic_stack_peek(&states);
        bool is_launcher = (state == APP_LAUNCHER_MAIN || state == APP_LAUNCHER_PRESETS || state == APP_LAUNCHER_FILE);

        //Handling of transition inputs
        if (IsKeyPressed(KEY_ESCAPE)) { //ESCAPE IS MANADGED HERE. ADD NEW PANELS IF NECESSARY
            if (generic_stack_size(&states) > 1) {
                if (state == APP_EDITTING) info_panel.edit_mode = false;
                else if (state == APP_INFO) info_panel.is_open = false;
                else if (state == APP_ADDING) adding_panel.is_open = false;
                generic_stack_pop(&states, &previous_state);
                if (generic_stack_size(&states) > 0) state = (AppState)generic_stack_peek(&states);
                else break;
            } else if (state == APP_SIMULATION) generic_stack_push(&states, (void*)APP_LAUNCHER_MAIN); // Only open launcher if in simulation
        } else if (!is_launcher && IsKeyPressed(KEY_P) && state != APP_EDITTING && state != APP_ADDING) {
            if (!ds_is_paused(&states, &previous_state, true, APP_PAUSED)) generic_stack_push(&states, (void*)APP_PAUSED);
        } else if (!is_launcher && IsKeyPressed(KEY_N) && (state == APP_SIMULATION || state == APP_PAUSED || state == APP_INFO)) {
            ui_adding_panel_open(&adding_panel);
            generic_stack_push(&states, (void*)APP_ADDING);
        } // no "else" because this one is not exclusive
        if (!is_launcher && (IsKeyPressed(KEY_T)) && state != APP_EDITTING && state != APP_ADDING) {
            if (state == APP_INFO && target != info_panel.selected) target = info_panel.selected;
            else target = NULL;
        }
        
        // 2. Update physics & camera
        //--------------------------------------------------------------------------------------
        if (!is_launcher && state != APP_ADDING && state != APP_EDITTING) re_zoom_pan_fullscreen(&camera, &zoom, zoomSpeed);

        float effective_step = sim_config.physics_step; //needed to allow negative timesteps (go back in time)
        if (!is_launcher && !ds_is_paused(&states, &previous_state, false, APP_PAUSED) && state != APP_ADDING && state != APP_EDITTING) {
            physics_accumulator += GetFrameTime() * sim_config.multiplier * 86400.0f; //total time that has to be computed for this frame ("+" rather than "=" so futures frames can compensate)
            
            if (fabsf(sim_config.multiplier) > 10*launcher.loaded_config.multiplier) { 
                float dynamic_factor = fminf(fabsf(sim_config.multiplier) / 1000.0f, sim_config.max_physics_step_factor);
                effective_step = sim_config.physics_step * dynamic_factor;
            }
            effective_step = fmaxf(effective_step, sim_config.physics_step);

            float step_to_use = (sim_config.multiplier >= 0) ? effective_step : -effective_step;
            while (fabsf(physics_accumulator) >= effective_step) { 
                bool do_trail = false; //do this computing step has to be added to the trail ?
                trail_accumulator += effective_step;
                if (trail_accumulator >= sim_config.trail_step) { 
                    do_trail = true;
                    trail_accumulator -= sim_config.trail_step;
                }
                
                ph_compute_physics(&bodies, step_to_use, do_trail, sim_config.trail_length);
                physics_accumulator -= step_to_use;
                total_time += step_to_use;
            }
            // Simulation speed & trails control
            if (IsKeyDown(KEY_RIGHT)) sim_config.trail_length++;
            if (IsKeyDown(KEY_LEFT) && sim_config.trail_length > 0) sim_config.trail_length--;
            if (IsKeyDown(KEY_UP))   sim_config.multiplier += GetFrameTime() * 3 * (1 + pow((fabsf(sim_config.multiplier)),0.6));
            if (IsKeyDown(KEY_DOWN) ) sim_config.multiplier -= GetFrameTime() * 3 * (1 + pow(fabsf(sim_config.multiplier),0.6));
            if (IsKeyPressed(KEY_R)) sim_config.multiplier = launcher.loaded_config.multiplier;
        }

        // 3. Rendering
        //--------------------------------------------------------------------------------------
        // Drawing
        BeginDrawing();
            ClearBackground(BLACK);
            if (is_launcher) {
                bool done = ui_launcher_update_and_draw(&launcher, &bodies, &states);
                if (done) {
                    sim_config = launcher.loaded_config; // loaded parameters are used !
                    p0 = ph_momentum(&bodies);
                    E0 = ph_energy(&bodies);
                    total_time = 0.0f; physics_accumulator = 0.0f; trail_accumulator = 0.0f;
                    camera.zoom = zoom = sim_config.zoom; 
                    camera.target = (Vector2){0, 0};
                    target = NULL;
                }
            } else {
                // Text
                if (IsKeyPressed(KEY_F3)) text_hidden = !text_hidden;
                if (!text_hidden) re_draw_text(&bodies, p0, E0, total_time, &sim_config, &states, target, &info_panel, effective_step);

                // Update target
                if (target) camera.target = ph_get_extrapolated_position(target, physics_accumulator);

                BeginMode2D(camera);
                    re_draw2D_elts(&bodies, camera, physics_accumulator);
                EndMode2D();

                ui_hover_and_click(&bodies, camera, &info_panel, adding_panel.is_open, &states, target, physics_accumulator);
                ui_info_panel_update_and_draw(&info_panel, &bodies, &target, sim_config.trail_length, state, &states);
                ui_adding_panel_update_and_draw(&adding_panel, &bodies, &states);
            }
        EndDrawing();      
    }

    //De-Initialization
    CloseWindow(); //Close window and OpenGL context
    ds_bodies_list_destroy(bodies); //Free memory
    return 0;
}
