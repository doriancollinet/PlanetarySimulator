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
    body_t Sun, Mercury, Venus, Earth, Jupiter, Saturn, Uranus, Neptune, Mars;
    ds_body_init_from_raw(&Sun,"Sun",1.989e30,0,0,0,0,696.342e6,ORANGE);
    ds_body_init_from_raw(&Earth,"Earth",5.972e24,1.496e11,0,0,29780.0,6378e3,BLUE);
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
    float multiplier = 1.0f; // multiplier for the time step (for faster or slower simulation) (temporary solution)
    // int target_fps = GetMonitorRefreshRate(GetCurrentMonitor()); // Get the monitor refresh rate to set the target FPS of the simulation
    int target_fps = 144; // Set the target FPS to 60 (temporary solution, because GetMonitorRefreshRate doesn't work on linux for some reason)
    // printf("Target FPS: %d\n", GetMonitorRefreshRate(GetCurrentMonitor()));
    float dt=86400.0f; // timestep of the simulation in seconds (1 day) 
    SetTargetFPS(target_fps); // Set our simulation to run at 60 frames-per-second4
    float total_time = 0.0f; // variable to keep track of the simulation total time in seconds
    bool text_hidden = false; // Used to hide/show the text with H key

    //Other simulation parameters/data
    Vector2 p0 = ph_momentum(&bodies);
    double E0 = ph_energy(&bodies);
    int trail_length = 300;
    bool is_paused = false;  // Track if we're in paused state (independent of overlays)
    AppState state = APP_SIMULATION; //designates the current state of the application
    void* previous_state; //Used as a trash because of how pop function works
    generic_stack_t states; //contains stacked states of the simulation
    int stack_size;
    generic_stack_init(&states, NULL, NULL, NULL);
    generic_stack_push(&states, (void*)state);

    SetExitKey(KEY_GRAVE); //Disable the default exit key (ESC) so that it can be used to close a panel
    //Main simulation loop
    while (!WindowShouldClose()) { // Detect window close button or ESC key (if no panel is open)
        stack_size = generic_stack_size(&states);

        // 1. Mise à jour de l'état courant depuis la pile
        //--------------------------------------------------------------------------------------
        if (stack_size == 0) {
            break; //stack is empty : simulation has been closed
        }
        state = (AppState)generic_stack_peek(&states);

        // 2. Gestion des entrées globales (Transitions d'état)
        //--------------------------------------------------------------------------------------
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (state == APP_EDITTING) info_panel.edit_mode = false;
            else if (state == APP_INFO) info_panel.is_open = false;
            else if (state == APP_ADDING) adding_panel.is_open = false;
            else if (state == APP_PAUSED) is_paused = false;
            generic_stack_pop(&states, &previous_state);
            state = (AppState)generic_stack_peek(&states); // Update state after pop
        } else if (IsKeyPressed(KEY_P) && state != APP_EDITTING && state != APP_ADDING) {
            is_paused = !is_paused;
            if (is_paused) {
                generic_stack_push(&states, (void*)APP_PAUSED);
            } else {
                // Remove APP_PAUSED from the stack wherever it is
                generic_list_elmt_t* prev = NULL;
                generic_list_elmt_t* curr = generic_list_head(&states);
                while (curr != NULL) {
                    if ((AppState)generic_list_data(curr) == APP_PAUSED) {
                        void* data;
                        generic_list_rem_next(&states, prev, &data);
                        break;
                    }
                    prev = curr;
                    curr = generic_list_next(curr);
                }
            }
        } else if (IsKeyPressed(KEY_N) && (state == APP_SIMULATION || state == APP_PAUSED || state == APP_INFO)) {
            ui_adding_panel_open(&adding_panel);
            generic_stack_push(&states, (void*)APP_ADDING);
        } // no "else" because this one is not exclusive
        if (IsKeyPressed(KEY_T) && state != APP_EDITTING && state != APP_ADDING) {
            if (state == APP_INFO && target != info_panel.selected) target = info_panel.selected;
            else target = NULL;
        }
        
        // 3. Mise à jour physique et caméra
        //--------------------------------------------------------------------------------------
        if (state != APP_ADDING && state != APP_EDITTING)
            re_zoom_pan_fullscreen(&camera, &zoom, zoomSpeed);
        if (target) camera.target = target->pos; // If a body is selected, the camera target follows it

        float timestep = dt * multiplier / target_fps * 100;
        if (!is_paused && state != APP_ADDING && state != APP_EDITTING) {
            ph_compute_physics(&bodies, timestep, total_time, trail_length);
            total_time += timestep;

            if (IsKeyDown(KEY_RIGHT)) trail_length += 1;
            if (IsKeyDown(KEY_LEFT) && trail_length > 0) trail_length -= 1;
            
            if (IsKeyDown(KEY_UP) && multiplier<10) {
                multiplier += 0.05f/target_fps*60;
                if ((int)GetTime() % 2 == 0) trail_length -= 1; //to compensate the increase of speed and keep about the same trail length
            }
            if (IsKeyDown(KEY_DOWN) && multiplier>0.05f/target_fps*60) {
                multiplier -= 0.05f/target_fps*60;
                if ((int)GetTime() % 2 == 0) trail_length += 1; //to compensate the decrease of speed and keep about the same trail length
            }
            if (IsKeyPressed(KEY_R)) multiplier = 1.0f;
        }

        // 4. Détection du clic sur un corps
        //--------------------------------------------------------------------------------------

        // 5. Rendu
        //--------------------------------------------------------------------------------------
        //Text
        if (IsKeyPressed(KEY_F3)) text_hidden = !text_hidden;
        if (!text_hidden) re_draw_text(&bodies, p0, E0, total_time, multiplier, timestep, trail_length, state);

        // Drawing
        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode2D(camera);
                re_draw2D_elts(&bodies, camera);
            EndMode2D();
            bool was_info_open = info_panel.is_open;
            ui_hover_and_click(&bodies, camera, &info_panel, adding_panel.is_open);
            if (!was_info_open && info_panel.is_open) generic_stack_push(&states, (void*)APP_INFO);
            // Mise à jour et dessin des panels
            // bool info_was_editing = info_panel.edit_mode;
            ui_info_panel_update_and_draw(&info_panel, &bodies, &target, trail_length, state);
            ui_adding_panel_update_and_draw(&adding_panel, &bodies);
        EndDrawing();

        // 6. Synchronisation réactive (si le panel a été fermé via un bouton interne)
        //--------------------------------------------------------------------------------------
        state = (AppState)generic_stack_peek(&states);
        if (state == APP_EDITTING && !info_panel.edit_mode) {
            generic_stack_pop(&states, &previous_state);
        } else if (state == APP_INFO && !info_panel.is_open) {
            generic_stack_pop(&states, &previous_state);
        } else if (state == APP_ADDING && !adding_panel.is_open) {
            generic_stack_pop(&states, &previous_state);
        } else if (info_panel.edit_mode && (state == APP_INFO || state == APP_PAUSED)) {
            generic_stack_push(&states, (void*)APP_EDITTING);
        }        
    }

    //De-Initialization
    CloseWindow(); //Close window and OpenGL context
    ds_bodies_list_destroy(bodies); //Free memory
    return 0;
}