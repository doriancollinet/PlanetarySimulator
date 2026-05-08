#include "list.h"
#include "data_structures.h"


// Initialisation of a body through pointers. It has already been declared.
void ds_body_init(body_t* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius, Color* color) {
    body1->name = name;
    body1->mass = *mass;
    body1->pos.x = *x; 
    body1->pos.y = *y;
    body1->vel.x = *vx;
    body1->vel.y = *vy;
    body1->radius = *radius;
    body1->color = *color;
    generic_queue_init(&(body1->trail),NULL,NULL,NULL);
}

// Initialisation of a body through pointers. It has already been declared.
void ds_body_init_from_raw(body_t* body1, char* name, float mass, float x, float y, float vx, float vy, float radius, Color color) {
    body1->name = name;
    body1->mass = mass;
    body1->pos.x = x; 
    body1->pos.y = y;
    body1->vel.x = vx;
    body1->vel.y = vy;
    body1->radius = radius;
    body1->color = color;
    generic_queue_init(&(body1->trail),NULL,NULL,NULL); 
}

// Function to add a body to the bodies list
void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1) {
    generic_list_elmt_t* tail = generic_list_head(bodies_list);
    if (tail != NULL) {
        while (tail != NULL) {
            tail = generic_list_next(tail);
        }
    }
    generic_list_ins_next(bodies_list, tail, (void*)body1);
}

// Function to remove a body from the bodies list
void ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1) {
    generic_list_elmt_t* prev = NULL;
    generic_list_elmt_t* elem = generic_list_head(bodies_list);
    while (elem != NULL) {
        body_t* b = (body_t*)generic_list_data(elem);
        if (b == body1) {
            generic_list_rem_next(bodies_list, prev, NULL);
            return;
        }
        prev = elem;
        elem = generic_list_next(elem);
    }
}

//Destroys the list of all simulated celestial bodies (+each trail element and the trail itself).
void ds_bodies_list_destroy(generic_list_t bodies) {
    for(generic_list_elmt_t* current = generic_list_head(&bodies); current!=NULL; current=generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        generic_queue_t queue = bcurrent->trail;
        while (generic_queue_size(&queue)>0) {
            void* pos;
            generic_queue_dequeue(&queue, &pos);
            free(pos);
        }
        generic_queue_destroy(&bcurrent->trail);
    }
    generic_list_destroy(&bodies);
}