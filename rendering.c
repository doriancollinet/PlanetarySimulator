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
