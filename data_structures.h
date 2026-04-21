#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include "generic_list.h"
#include "raylib.h"


// Définition d'un body

typedef struct body {
    char* name;
    float mass;      // en kg
    Vector2 pos;     // en m
    Vector2 vel;     // en m/s
    float radius;    // en m
// what about adding a color ? (after having checked how it works on raylib)
} body_t ;



void ds_body_init(struct body* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius);


void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1);


void ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1);


#endif