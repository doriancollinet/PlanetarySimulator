// Définition d'un body

#include "generic_list.h"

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

// Fonction pour initialiser un body : on considère que le body a déjà été déclaré auparavant (mais il faut maintenant initialiser ses valeurs)

struct body ds_body_init(struct body* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius) {
    body1->name = name;
    body1->mass = *mass;
    body1->x = *x;
    body1->y = *y;
    body1->vx = *vx;
    body1->vy = *vy;
    body1->radius = *radius;
} ;

// Fonction pour ajouter un body à la liste des planètes

void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1) {
    integer_list_ins_next (bodies_list, integer_list_tail(bodies_list), body1);
} ;¨