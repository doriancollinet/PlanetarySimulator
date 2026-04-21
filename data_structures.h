#include "data_structures.c"
#include "generic_list.h"


// Définition d'un body

struct body {
    char* name;
    float mass;      // en kg
    float x;         // en m
    float y;         // en m
    float vx;        // en m/s
    float vy;        // en m/s
    float radius;    // en m
// pourquoi pas rajouter une couleur ? (après avoir vu comment marchait raylib)
} ;



void ds_body_init(struct body* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius);


void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1);


void ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1);