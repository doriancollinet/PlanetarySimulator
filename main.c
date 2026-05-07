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
    bool paused = false;
    float multiplier = 1.0f; // multiplier for the time step (for faster or slower simulation) (temporary solution)
    float saved_multiplier = 1.0f;
    // int target_fps = GetMonitorRefreshRate(GetCurrentMonitor()); // Get the monitor refresh rate to set the target FPS of the simulation
    int target_fps = 144; // Set the target FPS to 60 (temporary solution, because GetMonitorRefreshRate doesn't work on linux for some reason)
    // printf("Target FPS: %d\n", GetMonitorRefreshRate(GetCurrentMonitor()));
    float dt=86400.0f;               // timestep of the simulation in seconds (1 day) 
    SetTargetFPS(target_fps);               // Set our simulation to run at 60 frames-per-second4
    float total_time = 0.0f;                // variable to keep track of the simulation total time in seconds
    //--------------------------------------------------------------------------------------

    // Main simulation loop
    while (!WindowShouldClose()) {   // Detect window close button or ESC key
        // Constants
        //----------------------------------------------------------------------------------
        Vector2 p0 = ph_momentum(&bodies);
        double E0 = ph_energy(&bodies);
        DrawText("Controls:", 10, 330, 20, GRAY);
        DrawText("- UP/DOWN : set the speed", 10, 360, 20, GRAY);
        DrawText("- R : reset the speed", 10, 390, 20, GRAY);
        DrawText("- P : pause/resume", 10, 420, 20, GRAY);
        DrawText("- Mouse wheel : zoom in/out", 10, 450, 20, GRAY);
        DrawText("- Right click + drag : pan the camera", 10, 480, 20, GRAY);
        DrawText("- F : toggle fullscreen", 10, 510, 20, GRAY);
        DrawText("- N : add a celestial body to the simulation", 10, 540, 20, GRAY);
        DrawText("- Click a body : show info panel", 10, 570, 20, GRAY);
        DrawText("- ->/<- change trail length", 10, 600, 20, GRAY);


        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            float timestep = dt*multiplier;

            ClearBackground(BLACK);

            DrawText(TextFormat("Total time: %.0f days", total_time/86400.0f), 10, 10, 20, LIGHTGRAY);
            DrawText(TextFormat("Multiplier = %.2f", multiplier),10,40,20,LIGHTGRAY);
            DrawText(TextFormat("FPS: %i", GetFPS()), 10, 70, 20, LIGHTGRAY);
            DrawText(TextFormat("Simulation step : %.2f day(s)", timestep/86400.0f), 10, 100, 20, LIGHTGRAY);
            DrawText(TextFormat("Time scale : %.2f day(s)/s", timestep/86400.0f*GetFPS()), 10, 130, 20, LIGHTGRAY);
            DrawText(TextFormat("Trail length : %d", trail_length), 10, 160, 20, LIGHTGRAY);
            DrawText(TextFormat("Momentum (%): px = %g",(ph_momentum(&bodies).x-p0.x)*100/p0.x),10,220,20,LIME);
            // DrawText(TextFormat("Momentum : px = %.3g",(ph_momentum(&bodies).x)),10,160,20,LIGHTGRAY);                
            DrawText(TextFormat("Momentum (%): py = %g",(ph_momentum(&bodies).y-p0.y)*100/p0.y),10,250,20,LIME);
            // DrawText(TextFormat("Momentum : py = %.3g",(ph_momentum(&bodies).y)),10,190,20,LIGHTGRAY);
            DrawText(TextFormat("Energy (%): E = %g", (ph_energy(&bodies)-E0)*100/E0),10,280,20,LIME);
            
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


            // Info panel
            ui_hover_and_click(&bodies, camera, &info_panel, adding_panel.is_open);
            bool was_editing = info_panel.is_open && info_panel.edit_mode;
            ui_info_panel_update_and_draw(&info_panel, &bodies);
            bool still_editing = info_panel.is_open && info_panel.edit_mode;
            if (still_editing) {
                if (!was_editing) saved_multiplier = multiplier; // multiplier saved when entering edition mode
                multiplier = 0.0f;
            } else if (was_editing) {
                multiplier = saved_multiplier;
            }

            // Adding panel
            if (IsKeyPressed(KEY_N)) {
                ui_adding_panel_open(&adding_panel);
                saved_multiplier = multiplier;
            }
            bool was_open = adding_panel.is_open;
            ui_adding_panel_update_and_draw(&adding_panel, &bodies);
            if (adding_panel.is_open) multiplier = 0.0f; // auto pause during user input
            else if (was_open) multiplier = saved_multiplier;

            ph_compute_physics(&bodies, timestep,total_time,trail_length);
            // re_draw_trail(&bodies);
            total_time += timestep;

            // if((int)total_time/86400%60==0) {
            //     printf("test %d\n",(int)total_time/86400);
            //     // print_trail(&Earth);
            // }

            
            if (IsKeyDown(KEY_RIGHT)) trail_length += 1;
            if (trail_length < 1) {
                trail_length = 1;
            }
            if (IsKeyDown(KEY_LEFT)) trail_length -= 1;
            if (IsKeyDown(KEY_UP)) {
                multiplier += 0.05f;
                // trail_length -=1;
            }
            if (multiplier > 10.00f) {
                multiplier = 10.00f;
            }
            if (IsKeyDown(KEY_DOWN)) {
                multiplier -= 0.05f;
                // trail_length +=1;
            }
            if (multiplier < 0.0f) {
                multiplier = 0.0f;
            }
            if (IsKeyPressed(KEY_R)) multiplier = 1.0f; //reset the multiplier to 1
            if (!adding_panel.is_open && IsKeyPressed(KEY_P)) {
                if (!paused) {
                    saved_multiplier = multiplier;
                    multiplier=0;
                } else {
                    multiplier = saved_multiplier;
                }
                paused = !paused;
            }
            


        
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

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    
    for(generic_list_elmt_t* current = generic_list_head(&bodies); current!=NULL; current=generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        generic_queue_destroy(&bcurrent->trail);
    }
    generic_list_destroy(&bodies);
    //--------------------------------------------------------------------------------------

    return 0;
}