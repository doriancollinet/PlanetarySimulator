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

const char* re_text_state(AppState state) {
    return TextFormat(state==APP_SIMULATION ? "state : Simulation" : state==APP_PAUSED ? "state : Paused" : state == APP_STH_OPEN ? "state : Open" : "Unknown");
}

void re_draw_line(const char* text, TextCursor* cursor, Color color) {
    DrawText(text,cursor->x,cursor->y,cursor->fontSize,color);
    cursor->y+=cursor->fontSize*3/2;
}

void re_draw_text(generic_list_t* pbodies, Vector2 p0, double E0, float total_time, float multiplier, float timestep, int trail_length, AppState state) {
    TextCursor cursor = {10,10,20};
    Color col = LIGHTGRAY;
    re_draw_line(re_text_state(state),&cursor,col);
    re_draw_line(TextFormat("Total time: %.0f days", total_time/86400.0f),&cursor,col);
    re_draw_line(TextFormat("Multiplier = %.2f", multiplier),&cursor,col);
    re_draw_line(TextFormat("FPS: %i", GetFPS()),&cursor,col);
    re_draw_line(TextFormat("Simulation step : %.2f day(s)", timestep/86400.0f),&cursor,col);
    re_draw_line(TextFormat("Time scale : %.2f day(s)/s", timestep/86400.0f*GetFPS()),&cursor,col);
    re_draw_line(TextFormat("Trail length : %d", trail_length),&cursor,col);

    col = LIME;
    cursor.y+=cursor.fontSize*3/2;
    re_draw_line(TextFormat("Momentum (%): px = %g",(ph_momentum(pbodies).x-p0.x)*100/p0.x),&cursor,col);
    re_draw_line(TextFormat("Momentum (%): py = %g",(ph_momentum(pbodies).y-p0.y)*100/p0.y),&cursor,col);
    re_draw_line(TextFormat("Energy (%): E = %g", (ph_energy(pbodies)-E0)*100/E0),&cursor,col);

    col = GRAY;
    cursor.y+=cursor.fontSize*3/2;
    re_draw_line("Controls:",&cursor,col);
    re_draw_line("- UP/DOWN : set the speed",&cursor,col);
    re_draw_line("- R : reset the speed",&cursor,col);
    re_draw_line("- P : pause/resume",&cursor,col);
    re_draw_line("- Mouse wheel : zoom in/out",&cursor,col);
    re_draw_line("- Right click + drag : pan the camera",&cursor,col);
    re_draw_line("- F : toggle fullscreen",&cursor,col);
    re_draw_line("- N : add a celestial body to the simulation",&cursor,col);
    re_draw_line("- Click a body : show info panel",&cursor,col);
    re_draw_line("- ->/<- change trail length",&cursor,col);
}