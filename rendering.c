#include "rendering.h"

void re_draw_trail_body(body_t* pbody) {
    generic_queue_t queue = pbody->trail;
    int size = generic_queue_size(&queue);
    if (size>=2) {
        generic_list_elmt_t* current = generic_list_head(&queue);
        for(;generic_list_next(current)!=NULL;current=generic_list_next(current)) {
            Vector2* bi = (Vector2*)generic_list_data(current);
            Vector2* bj = (Vector2*)generic_list_data(generic_list_next(current));
            DrawLineV(*bi,*bj,pbody->color);
        }
    }
}

void re_draw_trail(generic_list_t* pbodies) {
    for (generic_list_elmt_t* current = generic_list_head(pbodies); current != NULL; current = generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        re_draw_trail_body(bcurrent);
    }
}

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

void re_draw_text_state(AppState state) {
    DrawText(TextFormat(state==APP_SIMULATION ? "Simulation" : state==APP_PAUSED ? "Paused" : state == APP_STH_OPEN ? "Open" : "Unknown"),10,700,20,LIGHTGRAY);
}

void re_draw_text(generic_list_t* pbodies, Vector2 p0, double E0, float total_time, float multiplier, float timestep, int trail_length, AppState state) {
    DrawText(TextFormat("Total time: %.0f days", total_time/86400.0f), 10, 10, 20, LIGHTGRAY);
    DrawText(TextFormat("Multiplier = %.2f", multiplier),10,40,20,LIGHTGRAY);
    DrawText(TextFormat("FPS: %i", GetFPS()), 10, 70, 20, LIGHTGRAY);
    DrawText(TextFormat("Simulation step : %.2f day(s)", timestep/86400.0f), 10, 100, 20, LIGHTGRAY);
    DrawText(TextFormat("Time scale : %.2f day(s)/s", timestep/86400.0f*GetFPS()), 10, 130, 20, LIGHTGRAY);
    DrawText(TextFormat("Trail length : %d", trail_length), 10, 160, 20, LIGHTGRAY);
    DrawText(TextFormat("Momentum (%): px = %g",(ph_momentum(pbodies).x-p0.x)*100/p0.x),10,220,20,LIME);
    // DrawText(TextFormat("Momentum : px = %.3g",(ph_momentum(&bodies).x)),10,160,20,LIGHTGRAY);           
    DrawText(TextFormat("Momentum (%): py = %g",(ph_momentum(pbodies).y-p0.y)*100/p0.y),10,250,20,LIME);
    // DrawText(TextFormat("Momentum : py = %.3g",(ph_momentum(&bodies).y)),10,190,20,LIGHTGRAY);
    DrawText(TextFormat("Energy (%): E = %g", (ph_energy(pbodies)-E0)*100/E0),10,280,20,LIME);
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
    re_draw_text_state(state);
}