/**
 * @file launcher.h
 * @brief Starting screen : choice of the configuration before the simulation begins
 *        Three available options : pre-determined configurations, file load or empty simulator. Can also be reopened from the simulation.
 * @date 2026-05-17
 */

#ifndef LAUNCHER_H
#define LAUNCHER_H

#include "raylib.h"
#include "data_structures.h"
#include "generic_stack.h"
#include "physics.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define LAUNCHER_PATH_LEN 512    // maximum length of the name of the file

/**
 * @brief Structure that represents the state of the launcher.
 */
typedef struct {
    char        last_path[LAUNCHER_PATH_LEN]; // last successfully loaded path
    bool        path_field_active;
    char        error_msg[256];               // error message
    simulation_config_t loaded_config;        // Stores the simulation parameters loaded from the file/preset
    FilePathList files;                       // List of files in configs/
    int         selected_idx;                 // Index of the currently selected file
    bool        files_loaded;                 // Flag to know if the list is up to date & not to reload at each frame
    char        save_name[64];                // Name for the file to save
} ui_launcher_t;

/**
 * @brief Initializes the launcher.
 */
void ui_launcher_init(ui_launcher_t* l);

 /**
  * @brief Updates and draws the launcher.
  * 
  * @param l the launcher panel itself
  * @param bodies the list of bodies
  * @param states the stack of states
  * @param current_config the current parameters of the simulation.
  * @return true if a configuration has been loaded, then the simulation can start
  * @return false 
  */
bool ui_launcher_update_and_draw(ui_launcher_t* l, generic_list_t* bodies, generic_stack_t* states, simulation_config_t* current_config);

/**
 * @brief Loads bodies from a CSV file.
 *
 * @param path is the path to the file (absolute or relative to the executable folder)
 * @param bodies is an initialized and empty list of bodies 
 * @return NULL if succeeds or a pointer to a static message of error
 * @param config is a pointer to the simulation_config_t struct to fill with loaded parameters.
 */
const char* load_bodies_from_file(const char* path, generic_list_t* bodies, simulation_config_t* config);

/**
 * @brief Saves current bodies and configuration to a CSV file.
 * 
 * @param filename Name of the file (without extension)
 * @param bodies List of bodies to save
 * @param config Current simulation configuration
 * @return const char* NULL if success, error message otherwise
 */
const char* save_bodies_to_file(const char* filename, generic_list_t* bodies, simulation_config_t* config);

/**
 * @brief Empties and destroys the list of bodies
 * @param bodies is the list that must be emptied
 */
void launcher_clear_bodies(generic_list_t* bodies);

#endif