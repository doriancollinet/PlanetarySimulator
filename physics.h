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
#include "ui.h"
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
 * @brief Calculate the acceleration of each body in a list of bodies due to gravity. It will update the acc field of each body in the list.
 * 
 * @param pbodies is a pointer towards the list of bodies.
 * @param dt timestep for CPA detection.
 * @param check_collisions if true, performs collision detection and fusion.
 * @param target pointer to the target body.
 * @param info_panel UI info panel.
 * @param states stack of application states.
 * @return true if a collision occurred (and a body was deleted), false otherwise.
 */
bool ph_compute_accelerations(generic_list_t* pbodies, float dt, bool check_collisions, body_t** target, ui_info_panel_t* info_panel, generic_stack_t* states);

/**
 * @brief Compute the physics of a list of bodies for a given time step. It will update the position and velocity of each body in the list.
 * 
 * @param pbodies is a pointer towards the list of bodies.
 * @param dt is the time step of the simulation.
 * @param update_trail if true, the trail of each body will be updated.
 * @param trail_length default trail length if not custom.
 * @param target pointer to the targetted body.
 * @param info_panel UI info panel.
 * @param states stack of application states.
 * @return void
 */
void ph_compute_physics(generic_list_t* pbodies, float dt, bool update_trail, int trail_length, body_t** target, ui_info_panel_t* info_panel, generic_stack_t* states);
/**
 * @brief Get the extrapolated position of a body based on its current state and a time offset.
 * 
 * @param b Pointer to the body.
 * @param t Time offset for extrapolation.
 * @return Vector2 The extrapolated position.
 */
Vector2 ph_get_extrapolated_position(const body_t* b, float t);

/**
 * @brief Updates the trail the condidered body.
 * 
 * @param bcurrent is the considered body.
 * @param trail_length Default trail length.
 */
void ph_update_trail(body_t* bcurrent, int trail_length);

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