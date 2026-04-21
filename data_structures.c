#include "generic_list.h"
#include "data_structures.h"

// Fonction pour initialiser un body : on considère que le body a déjà été déclaré auparavant (mais il faut maintenant initialiser ses valeurs)

void ds_body_init(struct body* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius) {
    body1->name = name;
    body1->mass = *mass;
    body1->x = *x;   // peut-être devra-t-il être remplacé par un vecteur 2 de raylib
    body1->y = *y;
    body1->vx = *vx;
    body1->vy = *vy;
    body1->radius = *radius;
}

// Fonction pour ajouter un body à la liste des planètes

void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1) {
    integer_list_ins_next (bodies_list, integer_list_tail(bodies_list), body1);
}

// Fonction pour supprimer un body de la liste des planètes

void ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1) {
    generic_list_elmt_t* elem;
    for (elem = generic_list_head(bodies_list); elem != generic_list_tail(bodies_list); elem = generic_list_next (elem)) {
        if (generic_list_next(elem) == body1) {
            generic_list_rem_next(bodies_list, elem, NULL); // attention au dernier élément de la liste, il n'a pas de suivant
        }
    }
}