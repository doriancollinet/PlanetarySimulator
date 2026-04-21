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
    // body_t moon;
    ds_body_init_from_raw(&body1,"Sun",1.989e30,0,0,0,0,696.342e6);
    ds_body_init_from_raw(&body2,"Earth",5.972e24,1.496e11,0,0,29780.0,6378e3);
    // ds_body_init_from_raw(&moon,"Moon",7.342e22,1.496e11+384400000*90.0,0,0,29780.0+1022.0,17374e3);

    //Camera
    Camera2D camera = {0};
    camera.target = (Vector2)body1.pos; // What we look at (meters)
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f }; // centre of the screen
    camera.zoom = 1e-9f; // conversion m -> pixels (1e11 -> 100 pixels) : links the physical space to the screen pixels !
    camera.rotation = 0.0f;

    int fps = 60;
    // float time_on_screen = 1.0f/fps;            // time between 2 frames in seconds 
    float dt=86400.0f;               // timestep of the simulation in seconds (1 day) 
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

            DrawText("First test : 2 bodies (+ moon)", 10, 10, 20, RAYWHITE);
            DrawCircleV((Vector2)body1.pos, 100*body1.radius, ORANGE);
            DrawCircleV((Vector2)body2.pos, 1000*body2.radius, BLUE);
            // DrawCircleV((Vector2)moon.pos, 100*moon.radius, GRAY);
            ph_2bodies_acceleration(&body1, &body2, dt);
            // ph_2bodies_acceleration(&body1, &moon, dt);
            // ph_2bodies_acceleration(&body2, &moon, dt);
            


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