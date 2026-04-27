//Including the standard libraries
#include <stdio.h>

//Including our libraries
#include "raylib.h"

//Including the project files
#include "data_structures.h"
#include "physics.h"


// #include "data_structures.c"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void) {
    // Initialization
    //--------------------------------------------------------------------------------------
    int screenWidth0 = 1800;
    int screenHeight0 = 1000;
    InitWindow(screenWidth0, screenHeight0, "PlanetarySimulator - Dorian & Séverin");
    int screenWidth = GetMonitorWidth(GetCurrentMonitor());
    int screenHeight = GetMonitorHeight(GetCurrentMonitor());
    ToggleBorderlessWindowed();

    //2 bodies
    body_t Sun;
    body_t Earth;
    // body_t Jupiter;
    ds_body_init_from_raw(&Sun,"Sun",1.989e30,0,0,0,0,696.342e6);
    ds_body_init_from_raw(&Earth,"Earth",5.972e24,1.496e11,0,0,29780.0,6378e3);
    // ds_body_init_from_raw(&Jupiter,"Jupiter",1.898e27,7.785e11,0,0,13070.0,69911e3);

    //list of bodies
    generic_list_t bodies;
    generic_list_init(&bodies,NULL,NULL,NULL);
    generic_list_ins_next(&bodies,NULL,(void*)&Sun);
    generic_list_ins_next(&bodies,NULL,(void*)&Earth);
    // generic_list_ins_next(&bodies,NULL,(void*)&Jupiter);


    //Camera
    Camera2D camera = {0};
    camera.target = (Vector2)Sun.pos; // What we look at (meters)
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f }; // centre of the screen
    float zoom = 1e-9f;
    float zoomSpeed = 1.1f;
    camera.zoom = zoom; // conversion m -> pixels (1e11 -> 100 pixels) : links the physical space to the screen pixels !
    camera.rotation = 0.0f;

    float multiplier = 1.0f; // multiplier for the time step (for faster or slower simulation) (temporary solution)
    int target_fps = GetMonitorRefreshRate(GetCurrentMonitor()); // Get the monitor refresh rate to set the target FPS of the simulation
    // int target_fps = 155;
    printf("Target FPS: %d\n", GetMonitorRefreshRate(GetCurrentMonitor()));
    float dt=86400.0f/2;               // timestep of the simulation in seconds (1 day) 
    SetTargetFPS(target_fps);               // Set our simulation to run at 60 frames-per-second4
    float total_time = 0.0f;                   // variable to keep track of the simulation total time in seconds
    //--------------------------------------------------------------------------------------

    // Main simulation loop
    while (!WindowShouldClose()) {   // Detect window close button or ESC key
        // Constants
        //----------------------------------------------------------------------------------
        Vector2 p0 = ph_momentum(&bodies);
        double E0 = ph_energy(&bodies);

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
            DrawText(TextFormat("Momentum (relative): px = %.2f",(ph_momentum(&bodies).x-p0.x)/p0.x),10,190,20,LIME);
            // DrawText(TextFormat("Momentum : px = %.3g",(ph_momentum(&bodies).x)),10,160,20,LIGHTGRAY);                
            DrawText(TextFormat("Momentum (relative): py = %.2f",(ph_momentum(&bodies).y-p0.y)/p0.y),10,220,20,LIME);
            // DrawText(TextFormat("Momentum : py = %.3g",(ph_momentum(&bodies).y)),10,190,20,LIGHTGRAY);
            DrawText(TextFormat("Energy (relative): e = %.2f", (ph_energy(&bodies)-E0)/E0),10,250,20,LIME);
            DrawText("Controls:", 10, 300, 20, GRAY);
            DrawText("- UP/DOWN : increase/decrease the time multiplier", 10, 330, 20, GRAY);
            DrawText("- R : reset the time multiplier to 1", 10, 360, 20, GRAY);
            DrawText("- P : pause the simulation", 10, 390, 20, GRAY);
            DrawText("- Mouse wheel : zoom in/out", 10, 420, 20, GRAY);
            DrawText("- Right click + drag : pan the camera", 10, 450, 20, GRAY);
            DrawText("- F : toggle fullscreen", 10, 480, 20, GRAY);

            BeginMode2D(camera);

            DrawCircleV((Vector2)Sun.pos, 100*Sun.radius, ORANGE);
            DrawCircleV((Vector2)Earth.pos, 1000*Earth.radius, BLUE);
            // DrawCircleV((Vector2)Jupiter.pos, 100*Jupiter.radius, BROWN);
            
            ph_2bodies_acceleration(&Sun, &Earth, timestep);
            total_time += timestep;
            
            // ph_2bodies_acceleration(&Sun, &Jupiter, dt);
            
            if (IsKeyDown(KEY_UP)) multiplier += 0.05f;
            if (multiplier > 10.00f) {
                multiplier = 10.00f;
            }
            if (IsKeyDown(KEY_DOWN)) multiplier -= 0.05f;
            if (multiplier < 0.0f) {
                multiplier = 0.0f;
            }
            if (IsKeyPressed(KEY_R)) multiplier = 1.0f; //reset the multiplier to 1
            if (IsKeyPressed(KEY_P)) multiplier = 0.0f; //pause the simulation



        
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
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    generic_list_destroy(&bodies);
    //--------------------------------------------------------------------------------------

    return 0;
}