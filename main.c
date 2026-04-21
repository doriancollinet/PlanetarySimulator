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
    const int screenWidth = 1920;
    const int screenHeight = 1080;
    InitWindow(screenWidth, screenHeight, "PlanetarySimulator - Dorian & Séverin");

    //2 bodies
    body_t body1;
    body_t body2;
    ds_body_init_from_raw(&body1,"Sun",1.989e30,0,0,0,0,696.342e6);
    ds_body_init_from_raw(&body2,"Earth",5.972e24,1.496e11,0,0,29780.0,6378e3);
    // Vector2 ballPosition = { (float)screenWidth/2, (float)screenHeight/2 };

    //Camera
    Camera2D camera = {0};
    camera.target = (Vector2)body1.pos; // What we look at (meters)
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f }; // centre of the screen
    camera.zoom = 1e-9f; // conversion m -> pixels (1e11 -> 100 pixels) : links the physical space to the screen pixels !
    camera.rotation = 0.0f;

    int fps = 60;
    // float dt = 1.0f/fps;            // time step of the simulation, in seconds
    float dt=86400.0f; 
    SetTargetFPS(fps);               // Set our simulation to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main simulation loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
       
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
        BeginMode2D(camera);


            ClearBackground(BLACK);

            DrawText("First test : 2 bodies", 10, 10, 20, RAYWHITE);
            DrawCircleV((Vector2)body1.pos, 100*body1.radius, ORANGE);
            DrawCircleV((Vector2)body2.pos, 1000*body2.radius, BLUE);
            ph_2bodies_acceleration(&body1, &body2, dt);


            // DrawCircleV(ballPosition, 50, ORANGE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}