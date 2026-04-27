/**
 * @file physics.h
 * @brief Here we implement all the physics functions we will use in this projet.
 * @date 2026-04-21
 *  
 */

#ifndef PHYSICS_H
#define PHYSICS_H

#include <stdio.h>
#include <math.h>
#include "data_structures.h"


/**
 * @brief Calculate the acceleration of two bodies due to gravity.
 * 
 * @param body1 is a pointer towards the first body.
 * @param body2 is a pointer towards the second body.
 * @param dt is the time step of the simulation.
 */
void ph_2bodies_acceleration(body_t* body1, body_t* body2, float dt);

/**
 * @brief Calculate the total momentum (quantité de mouvement) of a list of bodies.
 * 
 * @param pbodies is a pointer towards the list of bodies.
 * @return is a Vector2 containing the total momentum of the system in the x and y directions.
 */
Vector2 ph_momentum(generic_list_t* pbodies);

/**
 * @brief Calculate the total energy of a list of bodies (kinetic + potential).
 * 
 * @param pbodies is a pointer towards the list of bodies.
 * @return is a double : the total energy of the system in joules (J).
 */
double ph_energy(generic_list_t* pbodies);



#endif