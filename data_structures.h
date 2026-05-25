/**
 * @file data_structures.h
 * @brief Here we implement all the data structures we will use in this projet. Note : some stuctures from the raylib library are used.
 * @date 2026-04-21
 *  
 */

#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include "list.h"
#include "raylib.h"
#include "generic_queue.h"
#include "generic_stack.h"

typedef enum {
    TRAIL_BASIC,
    TRAIL_NO,
    TRAIL_CUSTOM,
} trail_state;

/**
 * @brief Data structure that represent a celestial body (planet, star, ...) with its main fixed or evolving data.
 * 
 */
typedef struct body {
    char* name;
    float mass;      // in kg
    Vector2 pos;     // in m
    Vector2 vel;     // in m/s
    float radius;    // in m
    Vector2 acc;     // in m/s^2
    Color color;
    generic_queue_t trail;
    trail_state trail_state;
    int trail_length;
} body_t ;

/**
 * @brief Will be used to separate parts of the main that should only concern a specific state of our app.
 * 
 */
typedef enum {
    APP_LAUNCHER_MAIN, // launcher open but no subpanel
    APP_LAUNCHER_PRESETS, // subpanel presets from launcher is open
    APP_LAUNCHER_FILE, // subpanel open_file from launcher is open
    APP_LAUNCHER_SAVE, // subpanel to save a config from launcher is open
    APP_SIMULATION, // simulation is running, no panel is open
    APP_PAUSED, // simulation is paused, no panel is open
    APP_INFO, //info panel is the last opened panel
    APP_EDITTING, //info_panel is open as well as its subpanel to edit a body
    APP_ADDING, //the panel to add a body is open
} AppState;

/**
 * @brief Structure to hold simulation configuration parameters loaded from a file.
 */
typedef struct {
    float physics_step;            // base calculation step (ex: 0.1 day)
    float trail_step;              // Interval between two trail dots
    float multiplier;              // Current speed of simulation
    int   trail_length;            // Number of displayed dots
    float zoom;                    // Current zoom
    float max_physics_step_factor; // Maximum factor for calculation step (1 -> unaffected)
} simulation_config_t;

/**
 * @brief Initialisation of a body through pointers. It has already been declared.
 * 
 * @param body1 is a pointer towards the body to be initialized.
 * @param name is a pointer towards a string to designate this body. 
 * @param mass is a pointer towards a float : the body's mass.
 * @param x is a pointer towards a float : the body's x position.
 * @param y is a pointer towards a float : the body's y position.
 * @param vx is a pointer towards a float : the body's x velocity.
 * @param vy is a pointer towards a float : the body's y velocity.
 * @param radius is a pointer towards a float : the body's radius.
 * @param color is a pointer towards a struct Color : the body's color in the simulation.
 */
void ds_body_init(struct body* body1, char* name, float* mass, float* x, float* y, float* vx, float*vy, float* radius, Color* color);

/**
 * @brief Initialisation of a body without pointers. The body has already been declared.
 * 
 * @param body1 is a pointer towards the body to be initialized.
 * @param name is a pointer towards a string to designate this body.
 * @param mass is a float : the body's mass.
 * @param x is a float : the body's x position.
 * @param y is a float : the body's y position.
 * @param vx is a float : the body's x velocity.
 * @param vy is a float : the body's y velocity.
 * @param radius is a float : the body's radius.
 * @param color is a struct Color : the body's color.
 */
void ds_body_init_from_raw(body_t* body1, char* name, float mass, float x, float y, float vx, float vy, float radius, Color color);

/**
 * @brief Inserting a body in the list of all simulated celestial bodies.
 * 
 * @param bodies_list is a pointer towards the list of all simulated celestial bodies.
 * @param body1 is a pointer towards the body to be inserted.
 */
void ds_bodies_list_append(generic_list_t* bodies_list, struct body* body1);

/**
 * @brief Removing a body from the list of all simulated celestial bodies.
 * 
 * @param bodies_list is a pointer towards the list of all simulated celestial bodies.
 * @param body1 is a pointer towards the body to be removed.
 */
bool ds_bodies_list_remove(generic_list_t* bodies_list, struct body* body1);

/**
 * @brief Destroys the queue containing the trail of a body. Use this function to free memory
 * 
 * @param body <body_t*> is a pointer towards the body to be freed.
 */
void ds_trail_destroy(body_t* body);

/**
 * @brief Destroys the list of all simulated celestial bodies (+each trail element and the trail itself).
 * 
 * @param bodies_list is a pointer towards the list of all simulated celestial bodies.
 */
void ds_bodies_list_destroy(generic_list_t bodies) ;

/**
 * @brief Checks if the simulation is paused (APP_PAUSED in the states stack) and, if asked, resumes it by removing this state from the stack.
 * 
 * @param states is the stack containing the stacked & crossed states of the simulation.
 * @param previous_state is a void** towards a trash in the main.
 * @param suppress is a boolean deciding whether it should resume the simulation by suppressing APP_PAUSED from the stack.
 * @return true if APP_PAUSED was found (simulation is paused).
 * @return false if not.
 */
bool ds_is_paused(generic_stack_t* states, void** previous_state, bool suppress, AppState search);

#endif