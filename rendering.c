#include "rendering.h"

//Draws the trail of a celestial body.
void re_draw_trail_body(body_t* pbody, float extrapolation_time) {
    generic_queue_t queue = pbody->trail;
    int size = generic_queue_size(&queue);
    if (size>=2) {
        int i = 0;
        generic_list_elmt_t* current = generic_list_head(&queue);
        for(;generic_list_next(current)!=NULL;current=generic_list_next(current)) {
            Vector2* bi = (Vector2*)generic_list_data(current);
            Vector2* bj = (Vector2*)generic_list_data(generic_list_next(current));
            
            // Effet "Fade away" : les points les plus anciens (index faible) sont plus transparents
            float alpha = (float)i / (float)size;
            DrawLineV(*bi, *bj, Fade(pbody->color, alpha));
            // DrawLineV(*bi, *bj, pbody->color);
            i++;
        }
        // Link last point with the new extrapolated position
        Vector2* last_pos = (Vector2*)generic_list_data(generic_list_tail(&queue));
        float t = extrapolation_time;
        Vector2 extrapolated_pos = ph_get_extrapolated_position(pbody, t);
        DrawLineV(*last_pos, extrapolated_pos, pbody->color);
    }
}

//Draws the trails of all celestial bodies.
void re_draw_trail(generic_list_t* pbodies, float extrapolation_time) {
    for (generic_list_elmt_t* current = generic_list_head(pbodies); current != NULL; current = generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        if (bcurrent->trail_length>1) re_draw_trail_body(bcurrent, extrapolation_time);
    }
}

//Prints the trail of a celestial body to the console (for debugging purposes).
void print_trail(body_t* pbody) {
    generic_queue_t queue = pbody->trail;
    int size = generic_queue_size(&queue);
    if (size>2) {
        generic_list_elmt_t* current = generic_list_head(&queue);
        for(;generic_list_next(current)!=NULL;current=generic_list_next(current)) {
            Vector2* posi = (Vector2*)generic_list_data(current);
            Vector2* posj = (Vector2*)generic_list_data(generic_list_next(current));
            printf("(%f,%f)",posj->y,posi->y);
        }
    }
}

//Returns the text representation of the application state.
const char* re_text_state(AppState state) {
    switch 
    (state) {
        case APP_LAUNCHER_MAIN:
            return "Launcher (Main)";
        case APP_LAUNCHER_PRESETS:
            return "Launcher (Presets)";
        case APP_LAUNCHER_FILE:
            return "Launcher (File)";
        case APP_LAUNCHER_SAVE:
            return "Launcher (Save)";
        case APP_SIMULATION:
            return "Simulation";
        case APP_PAUSED:
            return "Paused";
        case APP_INFO:
            return "Info panel";
        case APP_EDITTING:
            return "Editing panel";
        case APP_ADDING:
            return "Adding panel";
        default:
            return "Unknown state";
    }
}

//Draws a line of text on the screen and moves the cursor to the next line.
void re_draw_line(const char* text, TextCursor* cursor, Color color) {
    DrawText(text,cursor->x,cursor->y,cursor->fontSize,color);
    cursor->y+=cursor->fontSize*3/2;
}

//Draws all the text on the screen.
void re_draw_text(generic_list_t* pbodies, Vector2 p0, double E0, double total_time, simulation_config_t* config, generic_stack_t* states, body_t* target,ui_info_panel_t* info_panel, float effective_step) {
    //Initialisation
    TextCursor cursor = {10,10,25};
    void* trash;
    AppState state = (AppState)generic_stack_peek(states);
    bool is_info_open = ds_is_paused(states, &trash, false, APP_INFO);
    bool is_paused = ds_is_paused(states, &trash, false, APP_PAUSED);
    
    //Bloc 1 : state of the simulation
    Color col = SKYBLUE;
    re_draw_line(re_text_state(state),&cursor,col);

    //Bloc 2 : main dynamic info
    col = LIGHTGRAY;
    re_draw_line(TextFormat("Total time: %.0f days", total_time/86400.0f), &cursor, col);
    re_draw_line(TextFormat("Multiplier = %.1f days/s", config->multiplier), &cursor, col);
    re_draw_line(TextFormat("Computing step : %.2f h", effective_step/3600.0f), &cursor, col);
    re_draw_line(TextFormat("Trail length : %d", config->trail_length), &cursor, col);
    if (state == APP_SIMULATION || state == APP_INFO) re_draw_line(TextFormat("FPS : %d", GetFPS()), &cursor, col);

    //Bloc 3 : Dynamic debugging info
    col = LIME;
    cursor.y+=cursor.fontSize*3/2;
    re_draw_line(TextFormat("Momentum : px = %.1f %%",(ph_momentum(pbodies).x-p0.x)*100/p0.x),&cursor,col);
    re_draw_line(TextFormat("Momentum : py = %.1f %%",(ph_momentum(pbodies).y-p0.y)*100/p0.y),&cursor,col);
    re_draw_line(TextFormat("Energy : E = %.1f %%", (ph_energy(pbodies)-E0)*100/E0),&cursor,col);

    //Bloc 4 : Controls display
    col = GRAY;
    cursor.y+=cursor.fontSize*3/2;
    re_draw_line("Controls:",&cursor,col);
    if (state != APP_ADDING && state != APP_EDITTING) {
        re_draw_line("- F5 : toggle fullscreen", &cursor, col);
        re_draw_line("- F3 : hide/show text", &cursor, col);
    } else {
        re_draw_line("- TAB : next field", &cursor, col);
        re_draw_line("- SHIFT+TAB : previous field", &cursor, col);
        cursor.y+=cursor.fontSize*3/2;
        re_draw_line("- ENTER : onfirm & exit", &cursor, col);
        re_draw_line("- ESC : ancel & exit", &cursor, col);
    }
    if (generic_stack_size(states) > 1) {
        if (state == APP_PAUSED) {
            re_draw_line("- ESC : resume", &cursor, col);
        } else if (state!=APP_ADDING && state!=APP_EDITTING) re_draw_line("- ESC : exit panel", &cursor, col);
    } else {
        re_draw_line("- ESC : open launcher", &cursor, col);
    }
    cursor.y += cursor.fontSize * 3 / 2;

    if (state == APP_SIMULATION || state == APP_PAUSED || state == APP_INFO) {
        // Interaction avec les corps (I, A/E, T, F)
        if (is_info_open) {
            re_draw_line("- TAB : next body", &cursor, col);
            re_draw_line("- SHIFT+TAB : previous body", &cursor, col);
            re_draw_line("- E : edit body properties", &cursor, col);
            re_draw_line("- SUPPR : delete body", &cursor, col);
            re_draw_line(target == info_panel->selected ? "- T : untarget selected body" : "- T : target selected body", &cursor, col);
        } else {
            if (generic_list_size(pbodies)>0) re_draw_line("- I or TAB : open info panel", &cursor, col);
            if (state == APP_SIMULATION && target != NULL) re_draw_line("- T : untarget", &cursor, col);
        }

        // Autres contrôles de simulation
        re_draw_line("- N : add a celestial body", &cursor, col);
        re_draw_line("- Click a body : show info panel", &cursor, col);
        re_draw_line("- Mouse wheel : zoom in/out", &cursor, col);
        if (target == NULL) re_draw_line("- Right click + drag : pan", &cursor, col);

        cursor.y+=cursor.fontSize*3/2;
        if (!is_paused) {
            re_draw_line("- P : pause", &cursor, col);
            re_draw_line("- UP/DOWN : set speed", &cursor, col);
            re_draw_line("- ->/<- set trail length", &cursor, col);
            re_draw_line("- R : reset speed", &cursor, col);
        } else re_draw_line("- P : resume", &cursor, col);
    }
}

//Calculates the radius to render for a celestial body, based on its actual radius and the camera zoom level, to ensure visibility.
float re_get_render_radius(Camera2D camera, body_t* b) {
    float minVisiblePixels = 1.5f; 
    float hierarchyExaggeration = powf(b->radius, 0.4f) * 0.006f;
    
    float dezoomWeight = camera.zoom / 1e-9f; 
    if (dezoomWeight > 1.0f) dezoomWeight = 1.0f; 
    
    float targetPixels = minVisiblePixels + (hierarchyExaggeration * dezoomWeight);
    if (targetPixels < 1.0f) targetPixels = 1.0f;

    return fmaxf(b->radius, targetPixels / camera.zoom);
}

// Draws all celestial bodies on the screen, with their trails and extrapolated positions based on their velocities, to create a smooth animation effect.
void re_draw2D_elts(generic_list_t* pbodies, Camera2D camera, float extrapolation_time) {
    generic_list_elmt_t* elem = generic_list_head(pbodies);
    for (; elem != NULL; elem = generic_list_next(elem)) {
        body_t* b = (body_t*)generic_list_data(elem);
        
        Vector2 renderPos = ph_get_extrapolated_position(b, extrapolation_time);
        
        re_draw_trail_body(b, extrapolation_time);

        float renderRadius = re_get_render_radius(camera, b);
        DrawCircleV(renderPos, renderRadius, b->color);
    }
}

// Handles zooming and panning of the camera based on mouse input, allowing the user to navigate the simulation space intuitively.
void re_zoom_and_pan(Camera2D* camera, float zoomSpeed) {
    float wheel = GetMouseWheelMove();
    if (wheel != 0) {
        Vector2 mouseWorldBefore = GetScreenToWorld2D(GetMousePosition(), *camera);
    
        if (wheel > 0) camera->zoom *= zoomSpeed;
        if (wheel < 0) camera->zoom /= zoomSpeed;
     
        Vector2 mouseWorldAfter = GetScreenToWorld2D(GetMousePosition(), *camera);
    
        camera->target.x += (mouseWorldBefore.x - mouseWorldAfter.x);
        camera->target.y += (mouseWorldBefore.y - mouseWorldAfter.y);
    }
            
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 delta = GetMouseDelta();
        camera->target.x -= delta.x / camera->zoom;
        camera->target.y -= delta.y / camera->zoom;
    }
}

// Toggles fullscreen mode and centers the window on the current monitor when the window is resized, ensuring an optimal viewing experience regardless of screen size or resolution.
void re_fullscreen(Camera2D* camera) {
    if (IsKeyPressed(KEY_F5)) ToggleBorderlessWindowed();
    if (IsWindowResized()) {
        camera->offset = (Vector2){ GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
        int monitor = GetCurrentMonitor();
        SetWindowPosition((GetMonitorWidth(monitor) - GetScreenWidth()) / 2, (GetMonitorHeight(monitor) - GetScreenHeight()) / 2);
    }
}