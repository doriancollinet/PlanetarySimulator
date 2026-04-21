#include "list.h"
#include "data_structures.h"


// Initialisation of a body through pointers. It has already been declared.
void ds_body_init(body_t* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius) {
    body1->name = name;
    body1->mass = *mass;
    body1->pos.x = *x; 
    body1->pos.y = *y;
    body1->vel.x = *vx;
    body1->vel.y = *vy;
    body1->radius = *radius;
}
// Initialisation of a body through pointers. It has already been declared.
void ds_body_init_from_raw(body_t* body1, char* name, float mass, float x, float y, float vx, float vy, float radius) {
    body1->name = name;
    body1->mass = mass;
    body1->pos.x = x; 
    body1->pos.y = y;
    body1->vel.x = vx;
    body1->vel.y = vy;
    body1->radius = radius;
}

// Function to add a body to the bodies list
void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1) {
    // integer_list_ins_next (bodies_list, integer_list_tail(bodies_list), body1);
}

// Function to remove from body the bodies list
void ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1) {
    // generic_list_elmt_t* elem;
    // for (elem = generic_list_head(bodies_list); elem != generic_list_tail(bodies_list); elem = generic_list_next (elem)) {
    //     if (generic_list_next(elem) == body1) {
    //         generic_list_rem_next(bodies_list, elem, NULL); // attention au dernier élément de la liste, il n'a pas de suivant
    //     }
    // }
}