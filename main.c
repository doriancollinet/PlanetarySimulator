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


//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void) {
    //Initialization
    int screenWidth0 = 1900;
    int screenHeight0 = 1000;
    InitWindow(screenWidth0, screenHeight0, "PlanetarySimulator - Dorian & Séverin");

    ui_adding_panel_t adding_panel;
    ui_adding_panel_init(&adding_panel);

    ui_info_panel_t info_panel;
    ui_info_panel_init(&info_panel);


    //Bodies
    body_t Sun, Mercury, Venus, Earth, Moon, Jupiter, Saturn, Uranus, Neptune, Mars;
    ds_body_init_from_raw(&Sun,"Sun",1.989e30,0,0,0,0,696.342e6,ORANGE);
    ds_body_init_from_raw(&Earth,"Earth",5.972e24,1.496e11,0,0,29780.0,6378e3,BLUE);
    ds_body_init_from_raw(&Moon, "Moon", 7.347e22, 1.496e11 + 3.844e8, 0, 0, 29780.0 + 1022.0, 1.737e6, LIGHTGRAY);
    ds_body_init_from_raw(&Jupiter,"Jupiter",1.898e27,7.785e11,0,0,13070.0,69911e3,BROWN);
    ds_body_init_from_raw(&Mercury, "Mercury", 3.301e23, 5.791e10,  0, 0,  47870.0, 2.4397e6,  GRAY);
    ds_body_init_from_raw(&Venus,   "Venus",   4.867e24, 1.082e11,  0, 0,  35020.0, 6.0518e6,  YELLOW);
    ds_body_init_from_raw(&Mars,    "Mars",    6.417e23, 2.279e11,  0, 0,  24130.0, 3.3895e6,  RED);
    ds_body_init_from_raw(&Saturn,  "Saturn",  5.683e26, 1.432e12,  0, 0,   9680.0, 5.8232e7,  ORANGE);
    ds_body_init_from_raw(&Uranus,  "Uranus",  8.681e25, 2.867e12,  0, 0,   6810.0, 2.5362e7,  SKYBLUE);
    ds_body_init_from_raw(&Neptune, "Neptune", 1.024e26, 4.515e12,  0, 100,   5430.0, 2.4622e7,  DARKBLUE);

    //list of bodies
    generic_list_t bodies;
    generic_list_init(&bodies,NULL,NULL,NULL);
    generic_list_ins_next(&bodies,NULL,(void*)&Sun);
    generic_list_ins_next(&bodies,NULL,(void*)&Earth);
    generic_list_ins_next(&bodies,NULL,(void*)&Moon);
    generic_list_ins_next(&bodies,NULL,(void*)&Jupiter);
    generic_list_ins_next(&bodies, NULL, (void*)&Mercury);
    generic_list_ins_next(&bodies, NULL, (void*)&Venus);
    generic_list_ins_next(&bodies, NULL, (void*)&Mars);
    generic_list_ins_next(&bodies, NULL, (void*)&Saturn);
    generic_list_ins_next(&bodies, NULL, (void*)&Uranus);
    generic_list_ins_next(&bodies, NULL, (void*)&Neptune);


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
    // int target_fps = GetMonitorRefreshRate(GetCurrentMonitor()); // Get the monitor refresh rate to set the target FPS of the simulation
    SetTargetFPS(target_fps); // Set our simulation to try run at defined frames-per-second4
    float total_time = 0.0f; // variable to keep track of the simulation total time in seconds
    float multiplier = 100.0f; //Number of days simulated every second (real second)
    float physics_accumulator = 0.0f; //Used to decide the simulation speed with a fixed computing step. It stores time for several steps in one frame.
    float trail_accumulator = 0.0f; //Used to manage the trail independently of the speed. It stores time.
    float PHYSICS_STEP = 8640.0f; // Calculation FIXED time step for the integration method
    const float TRAIL_STEP = 3.0*86400.0f;  // One dot of trail is kept from the calculation every "day".

    //Other simulation parameters/data
    Vector2 p0 = ph_momentum(&bodies);
    double E0 = ph_energy(&bodies);
    int trail_length = 145;
    AppState state = APP_SIMULATION; //designates the current state of the application
    void* previous_state; //Used as a trash because of how pop function works
    generic_stack_t states; //contains stacked states of the simulation
    int stack_size;
    generic_stack_init(&states, NULL, NULL, NULL);
    generic_stack_push(&states, (void*)state);
    bool text_hidden = false; // Used to hide/show the text with H key
    
    SetExitKey(KEY_GRAVE); //Disable the default exit key (ESC) so that it can be used to close a panel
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

        //Handling of transition inputs
        if (IsKeyPressed(KEY_ESCAPE)) { //ESCAPE IS MANADGED HERE. ADD NEW PANELS IF NECESSARY
            if (generic_stack_size(&states) > 1) {
                if (state == APP_EDITTING) info_panel.edit_mode = false;
                else if (state == APP_INFO) info_panel.is_open = false;
                else if (state == APP_ADDING) adding_panel.is_open = false;
                generic_stack_pop(&states, &previous_state);
                state = (AppState)generic_stack_peek(&states); // Update state after pop
            } else break; //stack is empty : simulation has been closed
        } else if (IsKeyPressed(KEY_P) && state != APP_EDITTING && state != APP_ADDING) {
            if (!ds_is_paused(&states, &previous_state, true, APP_PAUSED)) generic_stack_push(&states, (void*)APP_PAUSED);
        } else if (IsKeyPressed(KEY_N) && (state == APP_SIMULATION || state == APP_PAUSED || state == APP_INFO)) {
            ui_adding_panel_open(&adding_panel);
            generic_stack_push(&states, (void*)APP_ADDING);
        } // no "else" because this one is not exclusive
        if ((IsKeyPressed(KEY_T)) && state != APP_EDITTING && state != APP_ADDING) {
            if (state == APP_INFO && target != info_panel.selected) target = info_panel.selected;
            else target = NULL;
        }
        
        // 2. Update physics & camera
        //--------------------------------------------------------------------------------------
        if (state != APP_ADDING && state != APP_EDITTING)
            re_zoom_pan_fullscreen(&camera, &zoom, zoomSpeed);

        if (!ds_is_paused(&states, &previous_state, false, APP_PAUSED) && state != APP_ADDING && state != APP_EDITTING) {
            physics_accumulator += GetFrameTime() * multiplier * 86400.0f; //total time that has to be computed for this frame ("+" rather than "=" so futures frames can compensate)
            
            float current_step = (multiplier >= 0) ? PHYSICS_STEP : -PHYSICS_STEP; //needed to allow negative timesteps (go back in time)
            while (fabsf(physics_accumulator) >= PHYSICS_STEP) { 
                bool do_trail = false; //do this computing step has to be added to the trail ?
                trail_accumulator += PHYSICS_STEP; //this line is quite surprising ! we want to count the elapsed time just like for total_time
                if (trail_accumulator >= TRAIL_STEP) { //true if more than TRAIL_STEP elapsed since the last dot -> time for the next one
                    do_trail = true;
                    trail_accumulator -= TRAIL_STEP; //logically, we cut the time we decided to elapse between two dots
                }
                
                ph_compute_physics(&bodies, current_step, do_trail, trail_length);
                physics_accumulator -= current_step;
                total_time += current_step;
            }

            // Simulation speed & trails control
            if (IsKeyDown(KEY_RIGHT)) trail_length++;
            if (IsKeyDown(KEY_LEFT) && trail_length > 0) trail_length--;
            if (IsKeyDown(KEY_UP))   multiplier += GetFrameTime() * 3* (1 + pow((fabsf(multiplier)),0.6));
            if (IsKeyDown(KEY_DOWN) ) multiplier -= GetFrameTime() * 3* (1 + pow(fabsf(multiplier),0.6));
            if (IsKeyPressed(KEY_R)) multiplier = 100.0f;
        }

        // 3. Rendering
        //--------------------------------------------------------------------------------------
        //Text
        if (IsKeyPressed(KEY_F3)) text_hidden = !text_hidden;
        if (!text_hidden) re_draw_text(&bodies, p0, E0, total_time, multiplier, PHYSICS_STEP, trail_length, &states, target, &info_panel);

        // Update target
        if (target) camera.target = ph_get_extrapolated_position(target, physics_accumulator);

        // Drawing
        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode2D(camera);
                re_draw2D_elts(&bodies, camera, physics_accumulator);
            EndMode2D();

            ui_hover_and_click(&bodies, camera, &info_panel, adding_panel.is_open, &states, target, physics_accumulator);

            //Update & draw panels
            ui_info_panel_update_and_draw(&info_panel, &bodies, &target, trail_length, state, &states);
            ui_adding_panel_update_and_draw(&adding_panel, &bodies, &states);
        EndDrawing();      
    }

    //De-Initialization
    CloseWindow(); //Close window and OpenGL context
    ds_bodies_list_destroy(bodies); //Free memory
    return 0;
}