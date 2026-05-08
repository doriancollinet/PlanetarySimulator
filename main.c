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
    // Initialization
    //--------------------------------------------------------------------------------------
    int screenWidth0 = 1900;
    int screenHeight0 = 1000;
    InitWindow(screenWidth0, screenHeight0, "PlanetarySimulator - Dorian & Séverin");

    ui_adding_panel_t adding_panel;
    ui_adding_panel_init(&adding_panel);

    ui_info_panel_t info_panel;
    ui_info_panel_init(&info_panel);


    //3 bodies
    body_t Sun, Mercury, Venus, Earth, Jupiter, Saturn, Uranus, Neptune, Mars;
    ds_body_init_from_raw(&Sun,"Sun",1.989e30,0,0,0,0,696.342e6,ORANGE);
    ds_body_init_from_raw(&Earth,"Earth",5.972e24,1.496e11,0,0,29780.0,6378e3,BLUE);
    ds_body_init_from_raw(&Jupiter,"Jupiter",1.898e27,7.785e11,0,0,13070.0,69911e3,BROWN);
    ds_body_init_from_raw(&Mercury, "Mercury", 3.301e23, 5.791e10,  0, 0,  47870.0, 2.4397e6,  GRAY);
    ds_body_init_from_raw(&Venus,   "Venus",   4.867e24, 1.082e11,  0, 0,  35020.0, 6.0518e6,  YELLOW);
    ds_body_init_from_raw(&Mars,    "Mars",    6.417e23, 2.279e11,  0, 0,  24130.0, 3.3895e6,  RED);
    ds_body_init_from_raw(&Saturn,  "Saturn",  5.683e26, 1.432e12,  0, 0,   9680.0, 5.8232e7,  ORANGE);
    ds_body_init_from_raw(&Uranus,  "Uranus",  8.681e25, 2.867e12,  0, 0,   6810.0, 2.5362e7,  SKYBLUE);
    ds_body_init_from_raw(&Neptune, "Neptune", 1.024e26, 4.515e12,  0, 0,   5430.0, 2.4622e7,  DARKBLUE);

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
    camera.target = (Vector2)Sun.pos; // What we look at (meters)
    camera.offset = (Vector2){ screenWidth0/2.0f, screenHeight0/2.0f }; // centre of the screen
    float zoom = 1e-9f;
    float zoomSpeed = 1.1f;
    camera.zoom = zoom; // conversion m -> pixels (1e11 -> 100 pixels) : links the physical space to the screen pixels !
    camera.rotation = 0.0f;

    int trail_length = 300;
    float multiplier = 1.0f; // multiplier for the time step (for faster or slower simulation) (temporary solution)
    float saved_multiplier = 1.0f;
    // int target_fps = GetMonitorRefreshRate(GetCurrentMonitor()); // Get the monitor refresh rate to set the target FPS of the simulation
    int target_fps = 144; // Set the target FPS to 60 (temporary solution, because GetMonitorRefreshRate doesn't work on linux for some reason)
    // printf("Target FPS: %d\n", GetMonitorRefreshRate(GetCurrentMonitor()));
    float dt=86400.0f;               // timestep of the simulation in seconds (1 day) 
    SetTargetFPS(target_fps);               // Set our simulation to run at 60 frames-per-second4
    float total_time = 0.0f;                // variable to keep track of the simulation total time in seconds
    //--------------------------------------------------------------------------------------

    AppState state = APP_SIMULATION;
    AppState prev_state = state;
    bool info_panel_prev_open = false;
    bool info_panel_prev_edit_mode = false;
    bool adding_panel_prev_open = false;
    SetExitKey(0);
    bool ShouldClose = true;
    // Main simulation loop
    while (ShouldClose && !WindowShouldClose()) {   // Detect window close button or ESC key
        // Exit check
        if (state!=APP_STH_OPEN && !info_panel.is_open && IsKeyPressed(KEY_ESCAPE)) ShouldClose = false;

        // Constants
        Vector2 p0 = ph_momentum(&bodies);
        double E0 = ph_energy(&bodies);
        float timestep = dt*multiplier;

        //Text
        re_draw_text(&bodies,p0,E0,total_time,multiplier,timestep,trail_length);
        DrawText(TextFormat(state==APP_SIMULATION ? "Simulation" : state==APP_PAUSED ? "Paused" : state == APP_STH_OPEN ? "Open" : "Unknown"),10,700,20,LIGHTGRAY);

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(BLACK);
            
            //ALL 2D ELEMENTS ARE DRAWN HERE
            BeginMode2D(camera);
            generic_list_elmt_t* elem = generic_list_head(&bodies);
            for (; elem != NULL; elem = generic_list_next(elem)) {
                body_t* b = (body_t*)generic_list_data(elem);
                re_draw_trail_body(b);
                if (strcmp(b->name,"Earth")==0 || strcmp(b->name,"Mercury")==0 || strcmp(b->name,"Mars")==0 || strcmp(b->name,"Venus")==0) {
                    DrawCircleV(b->pos, 1000*b->radius, b->color);
                } else {
                    DrawCircleV(b->pos, 100 * b->radius, b->color);
                    DrawText(b->name,
                        (int)GetWorldToScreen2D(b->pos, camera).x,
                        (int)GetWorldToScreen2D(b->pos, camera).y - 15,
                        14,
                        WHITE);
                }
            }
            EndMode2D();

            // Handle pause/unpause with P key
            if (IsKeyPressed(KEY_P)) {
                if (state == APP_SIMULATION) {
                    state = APP_PAUSED;
                    saved_multiplier = multiplier;
                    multiplier = 0.0f;
                } else if (state == APP_PAUSED) {
                    state = APP_SIMULATION;
                    multiplier = saved_multiplier;
                }
            }

            if (state == APP_PAUSED) {
                multiplier = 0.0f;
            }

            //physics & trails
            if (state == APP_SIMULATION) {

                if (timestep>0) ph_compute_physics(&bodies, timestep,total_time,trail_length);
                total_time += timestep;

                if (IsKeyPressed(KEY_N)) {
                    prev_state = state;
                    ui_adding_panel_open(&adding_panel);
                    state = APP_STH_OPEN;
                    saved_multiplier = multiplier;
                }
            
                if (IsKeyDown(KEY_RIGHT)) trail_length += 1;
                if (trail_length < 1) {
                    trail_length = 1;
                }
                if (IsKeyDown(KEY_LEFT)) trail_length -= 1;
                if (IsKeyDown(KEY_UP)) multiplier += 0.05f;
                if (multiplier > 10.00f) {
                    multiplier = 10.00f;
                }
                if (IsKeyDown(KEY_DOWN)) multiplier -= 0.05f;
                if (multiplier < 0.0f) {
                    multiplier = 0.0f;
                }
                if (IsKeyPressed(KEY_R)) multiplier = 1.0f; //reset the multiplier to 1
                
            }

            if (state!=APP_STH_OPEN) {             
                float wheel = GetMouseWheelMove();
                if (wheel != 0) {
                    Vector2 mouseWorldBefore = GetScreenToWorld2D(GetMousePosition(), camera);
                
                    if (wheel > 0) zoom *= zoomSpeed;
                    if (wheel < 0) zoom /= zoomSpeed;
                
                    camera.zoom = zoom;
                
                    Vector2 mouseWorldAfter = GetScreenToWorld2D(GetMousePosition(), camera);
                
                    camera.target.x += (mouseWorldBefore.x - mouseWorldAfter.x);
                    camera.target.y += (mouseWorldBefore.y - mouseWorldAfter.y);
                }
            
                if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                    Vector2 delta = GetMouseDelta();
                    camera.target.x -= delta.x / camera.zoom;
                    camera.target.y -= delta.y / camera.zoom;
                }
            
                if (IsKeyPressed(KEY_F)) {
                    ToggleBorderlessWindowed();
                    // Update camera offset to match new screen dimensions
                    camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };
                }
            }

            // Info panel
            bool info_was_editing = info_panel_prev_open && info_panel_prev_edit_mode;
            if (info_panel.edit_mode && !info_panel_prev_edit_mode) {
                prev_state = state;
                state = APP_STH_OPEN;
                saved_multiplier = multiplier;
            }
            ui_hover_and_click(&bodies, camera, &info_panel, adding_panel.is_open);
            ui_info_panel_update_and_draw(&info_panel, &bodies);
            if (info_panel.edit_mode) {
                multiplier = 0.0f;
            } else if (info_was_editing) {
                multiplier = saved_multiplier;
                state = APP_SIMULATION;
            }
            info_panel_prev_open = info_panel.is_open;
            info_panel_prev_edit_mode = info_panel.edit_mode;

            // Adding panel
            ui_adding_panel_update_and_draw(&adding_panel, &bodies);
            if (adding_panel.is_open) {
                multiplier = 0.0f; // auto pause during user input
            } else if (adding_panel_prev_open) {
                multiplier = saved_multiplier;
                state = prev_state;
            }
            adding_panel_prev_open = adding_panel.is_open;

        EndDrawing();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow(); // Close window and OpenGL context
    ds_bodies_list_destroy(bodies);
    return 0;
}