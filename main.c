//Including the standard libraries
#include <stdio.h>
#include <string.h>

//Including our libraries
#include "raylib.h"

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
    //--------------------------------------------------------------------------------------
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

    //Time parameters
    float multiplier = 1.0f; // multiplier for the time step (for faster or slower simulation) (temporary solution)
    // int target_fps = GetMonitorRefreshRate(GetCurrentMonitor()); // Get the monitor refresh rate to set the target FPS of the simulation
    int target_fps = 144; // Set the target FPS to 60 (temporary solution, because GetMonitorRefreshRate doesn't work on linux for some reason)
    // printf("Target FPS: %d\n", GetMonitorRefreshRate(GetCurrentMonitor()));
    float dt=86400.0f; // timestep of the simulation in seconds (1 day) 
    SetTargetFPS(target_fps); // Set our simulation to run at 60 frames-per-second4
    float total_time = 0.0f; // variable to keep track of the simulation total time in seconds
    int iteration = 0;
    bool text_hidden = false; // Used to hide/show the text with H key

    //Other simulation parameters
    Vector2 p0 = ph_momentum(&bodies);
    printf("Initial momentum : px = %g, py = %g\n", p0.x, p0.y);
    double E0 = ph_energy(&bodies);
    printf("Initial energy : E = %g\n", E0);
    int trail_length = 300;
    AppState state = APP_SIMULATION; //designates the current state of the application (simulation running, paused, or a editing/adding a body)
    AppState prev_state = state; //used to store the previous state  
    bool info_panel_prev_edit_mode = false;
    bool adding_panel_prev_open = false;
    SetExitKey(0); //Disable the default exit key (ESC) so that it can be used to close a panel
    bool ShouldClose = false; //Used to close the window when ESC is pressed and no panel is open
    //--------------------------------------------------------------------------------------

    //Main simulation loop
    while (!ShouldClose && !WindowShouldClose()) { // Detect window close button or ESC key (if no panel is open)
        iteration++;
        //Exit check
        if (state == APP_SIMULATION && !info_panel.is_open && IsKeyPressed(KEY_ESCAPE)) ShouldClose = true;
        if (state == APP_PAUSED && IsKeyPressed(KEY_ESCAPE)) state = APP_SIMULATION;
        if (IsKeyPressed(KEY_T)) target = NULL; // Stop targetting when T is pressed, the camera will stay at the last targetted position

        //This line keeps the window centerd on one choosen body
        // camera.target = (Vector2)Sun.pos;
        if (target != NULL) camera.target = target->pos;        
        // if (targetted) DrawText("Targetted", 10, GetScreenHeight() -50, 20, RED);

        // Constants
        float timestep = dt*multiplier/target_fps*100; //the effective time step of the simulation ; independent of the targetted frame rate

        //Text
        if (state!=APP_STH_OPEN && IsKeyPressed(KEY_F3)) text_hidden = !text_hidden;
        if (!text_hidden) re_draw_text(&bodies,p0,E0,total_time,multiplier,timestep,trail_length,state);           

        //----------------------------------------------------------------------------------
        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            
            //ALL 2D ELEMENTS ARE DRAWN HERE
            BeginMode2D(camera);
            re_draw2D_elts(&bodies, camera);
            EndMode2D();

            // Handle pause/unpause with P key
            if (IsKeyPressed(KEY_P)) {
                if (state == APP_SIMULATION) {
                    state = APP_PAUSED;
                } else if (state == APP_PAUSED) {
                    state = APP_SIMULATION;
                }
            }

            //physics & trails
            if (state == APP_SIMULATION) {
                if (timestep>0) ph_compute_physics(&bodies, timestep,total_time,trail_length);
                total_time += timestep;

                if (IsKeyPressed(KEY_N)) {
                    prev_state = state;
                    ui_adding_panel_open(&adding_panel);
                    state = APP_STH_OPEN;
                }
                if (IsKeyDown(KEY_RIGHT)) trail_length += 1;
                if (trail_length < 1) {
                    trail_length = 1;
                }
                if (IsKeyDown(KEY_LEFT)) trail_length -= 1;
                if (IsKeyDown(KEY_UP)) {
                    multiplier += 0.05f/target_fps*60;
                    if (multiplier<10 && iteration%2==0) trail_length-=1;
                }
                if (multiplier > 10.00f) {
                    multiplier = 10.00f;
                }
                if (IsKeyDown(KEY_DOWN)) {
                    multiplier -= 0.05f/target_fps*60;
                    if (multiplier>0 && iteration%2==0) trail_length+=1;
                }
                if (multiplier < 0.0f) {
                    multiplier = 0.0f;
                }
                if (IsKeyPressed(KEY_R)) multiplier = 1.0f; //reset the multiplier to 1
            }

            //Zoom, camera pan & fullscreen managment
            if (state!=APP_STH_OPEN) re_zoom_pan_fullscreen(&camera, &zoom, zoomSpeed); 

            // Info panel
            bool info_was_editing = info_panel_prev_edit_mode;
            ui_hover_and_click(&bodies, camera, &info_panel, adding_panel.is_open);
            ui_info_panel_update_and_draw(&info_panel, &bodies, &target,trail_length);
            if (info_panel.edit_mode && !info_was_editing) {
                prev_state = state;
                state = APP_STH_OPEN;
            } else if (!info_panel.edit_mode && info_was_editing) {
                state = APP_SIMULATION;
            }
            info_panel_prev_edit_mode = info_panel.edit_mode;

            // Adding panel
            ui_adding_panel_update_and_draw(&adding_panel, &bodies);
            if (adding_panel.is_open) {
                state = prev_state;
                state = APP_STH_OPEN;
            } else if (adding_panel_prev_open) {
                state = prev_state;
            }
            adding_panel_prev_open = adding_panel.is_open;

        EndDrawing();
    }

    // De-Initialization
    CloseWindow(); // Close window and OpenGL context
    ds_bodies_list_destroy(bodies);
    return 0;
}