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
        //  quadratic extrapolation
        Vector2 extrapolated_pos = { pbody->pos.x + pbody->vel.x * t + 0.5f * pbody->acc.x * t * t, 
                                     pbody->pos.y + pbody->vel.y * t + 0.5f * pbody->acc.y * t * t };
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

void re_draw_line(const char* text, TextCursor* cursor, Color color) {
    DrawText(text,cursor->x,cursor->y,cursor->fontSize,color);
    cursor->y+=cursor->fontSize*3/2;
}

//Draws all the text on the screen.
void re_draw_text(generic_list_t* pbodies, Vector2 p0, double E0, float total_time, float multiplier, float PHYSICS_STEP, int trail_length, generic_stack_t* states, body_t* target,ui_info_panel_t* info_panel) {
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
    re_draw_line(TextFormat("Total time: %.0f days", total_time/86400.0f),&cursor,col);
    if (fabsf(multiplier)>10) re_draw_line(TextFormat("Multiplier = %.0f days/s", multiplier),&cursor,col);
    else re_draw_line(TextFormat("Multiplier = %.1f days/s", multiplier),&cursor,col);
    if (state!=APP_PAUSED) re_draw_line(TextFormat("FPS: %i", GetFPS()),&cursor,col);
    re_draw_line(TextFormat("Computing step : %.2f hours", PHYSICS_STEP/3600.0f),&cursor,col);
    re_draw_line(TextFormat("Trail length : %d", trail_length),&cursor,col);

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
        re_draw_line("- ENTER : Confirm & exit", &cursor, col);
        re_draw_line("- ESC : Cancel & exit", &cursor, col);
    }
    if (generic_stack_size(states) > 1) {
        if (state == APP_PAUSED) {
            re_draw_line("- ESC : resume", &cursor, col);
        } else if (state!=APP_ADDING && state!=APP_EDITTING) re_draw_line("- ESC : exit panel", &cursor, col);
    } else {
        re_draw_line("- ESC : exit simulation", &cursor, col);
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

void re_draw2D_elts(generic_list_t* pbodies, Camera2D camera, float extrapolation_time) {
    generic_list_elmt_t* elem = generic_list_head(pbodies);
    for (; elem != NULL; elem = generic_list_next(elem)) {
        body_t* b = (body_t*)generic_list_data(elem);
        
        // quadratique extrapolation
        float t = extrapolation_time;
        Vector2 renderPos = { b->pos.x + b->vel.x * t + 0.5f * b->acc.x * t * t, 
                              b->pos.y + b->vel.y * t + 0.5f * b->acc.y * t * t };
        
        re_draw_trail_body(b, extrapolation_time);

        float renderRadius = re_get_render_radius(camera, b);
        DrawCircleV(renderPos, renderRadius, b->color);

        // Display the name if the body is large enough on screen or is a primary star
        float screenRadius = renderRadius * camera.zoom;
        if (screenRadius > 15.0f || b->radius > 5e8) {
            Vector2 screenPos = GetWorldToScreen2D(renderPos, camera);
            int fontSize = 10;
            DrawText(b->name, (int)screenPos.x - MeasureText(b->name, fontSize)/2, (int)screenPos.y + (int)screenRadius + 4, fontSize, Fade(WHITE, 0.7f));
        }
    }
}

float re_get_render_radius(Camera2D camera, body_t* b) {
    float minVisiblePixels = 1.5f; 
    float hierarchyExaggeration = powf(b->radius, 0.4f) * 0.006f;
    
    float dezoomWeight = camera.zoom / 1e-9f; 
    if (dezoomWeight > 1.0f) dezoomWeight = 1.0f; 
    
    float targetPixels = minVisiblePixels + (hierarchyExaggeration * dezoomWeight);
    if (targetPixels < 1.0f) targetPixels = 1.0f;

    return fmaxf(b->radius, targetPixels / camera.zoom);
}

void re_zoom_pan_fullscreen(Camera2D* camera, float *zoom, float zoomSpeed) {
    float wheel = GetMouseWheelMove();
    if (wheel != 0) {
        Vector2 mouseWorldBefore = GetScreenToWorld2D(GetMousePosition(), *camera);
    
        if (wheel > 0) *zoom *= zoomSpeed;
        if (wheel < 0) *zoom /= zoomSpeed;
    
        camera->zoom = *zoom;
    
        Vector2 mouseWorldAfter = GetScreenToWorld2D(GetMousePosition(), *camera);
    
        camera->target.x += (mouseWorldBefore.x - mouseWorldAfter.x);
        camera->target.y += (mouseWorldBefore.y - mouseWorldAfter.y);
    }
            
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 delta = GetMouseDelta();
        camera->target.x -= delta.x / camera->zoom;
        camera->target.y -= delta.y / camera->zoom;
    }
            
    if (IsKeyPressed(KEY_F5)) {
        ToggleBorderlessWindowed();
        // Update camera offset to match new screen dimensions
        camera->offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };
    }
}