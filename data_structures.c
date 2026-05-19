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
    body1->trail_length = 300;
    body1->trail_state = TRAIL_BASIC;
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
    body1->trail_length = 300;
    body1->trail_state = TRAIL_BASIC;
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
bool ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1) {
    generic_list_elmt_t* prev = NULL;
    generic_list_elmt_t* elem = generic_list_head(bodies_list);
    void* data;
    while (elem != NULL) {
        if ((body_t*)generic_list_data(elem) == body1) {
            generic_list_rem_next(bodies_list, prev, &data);
            return true;
        }
        prev = elem;
        elem = generic_list_next(elem);
    }
    return false;
}
void ds_trail_destroy(body_t* body) {
    generic_queue_t queue = body->trail;
    while (generic_queue_size(&queue)>0) {
        void* pos;
        generic_queue_dequeue(&queue, &pos);
        free(pos);
    }
    generic_queue_destroy(&body->trail);
}

//Destroys the list of all simulated celestial bodies (+each trail element and the trail itself).
void ds_bodies_list_destroy(generic_list_t bodies) {
    for(generic_list_elmt_t* current = generic_list_head(&bodies); current!=NULL; current=generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        ds_trail_destroy(bcurrent);
        free(bcurrent->name);
        free(bcurrent);
    }
    generic_list_destroy(&bodies);
}

//Checks if the simulation is paused (APP_PAUSED in the states stack) and, if asked, resumes it by removing this state from the stack.
bool ds_is_paused(generic_stack_t* states, void** previous_state, bool suppress, AppState search) {
    bool pause_active = false;
    if (suppress) {
        generic_list_elmt_t* prev_p = NULL;
        generic_list_elmt_t* curr_p = generic_list_head(states);
        while (curr_p != NULL) {
            if ((AppState)generic_list_data(curr_p) == search) {
                generic_list_rem_next(states, prev_p, previous_state);
                pause_active = true;
                break;
            }
            prev_p = curr_p;
            curr_p = generic_list_next(curr_p);
        }
    } else {
        generic_list_elmt_t* it = generic_list_head(states);
        while (it != NULL) {
            if ((AppState)generic_list_data(it) == search) {
                pause_active = true;
                break;
            }
            it = generic_list_next(it);
        }
    }
    return pause_active;
}