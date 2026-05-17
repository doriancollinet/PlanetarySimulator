/**
 * @file launcher.h
 * @brief Starting screen : choice of the configuration before the simulation begins
 *        Three available options : pre-determined configurations, file load or empty simulator
 * @date 2026-05-17
 */

#ifndef LAUNCHER_H
#define LAUNCHER_H

#include "raylib.h"
#include "data_structures.h"
#include "generic_stack.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define LAUNCHER_PATH_LEN 512    // maximum length of the name of the file

/**
 * @brief Internal substate of the launcher
 */
typedef enum {
    LAUNCHER_MAIN,      // Main menu (3 buttons)
    LAUNCHER_PRESETS,   // List of presets
    LAUNCHER_FILE,      // Load file
} LauncherSub;

/**
 * @brief Structure that represents the state of the launcher.
 */
typedef struct {
    LauncherSub sub;
    char        file_path[LAUNCHER_PATH_LEN]; // file path typed by the user
    bool        path_field_active;
    char        error_msg[256];               // error message
} ui_launcher_t;

/**
 * @brief Initializes the launcher.
 */
void ui_launcher_init(ui_launcher_t* l);

/**
 * @brief Updates and draws the launcher.
 * @return true a configuration has been loaded, then the simulation can start
 */
bool ui_launcher_update_and_draw(ui_launcher_t* l, generic_list_t* bodies, generic_stack_t* states);

/**
 * @brief Load bodies from a CSV file.
 *
 * @param path is the path to the file (absolute or relative to the executable folder)
 * @param bodies is an initialized and empty list of bodies 
 * @return NULL if succeeds or a pointer to a static message of error
 */
const char* load_bodies_from_file(const char* path, generic_list_t* bodies);

/**
 * @brief Empty and destroys the list of bodies
 * @param bodies is the list that must be emptied
 */
void launcher_clear_bodies(generic_list_t* bodies);

#endif