/**
 * @file ui.h
 * @brief Here we implement the user interface so he can interact with the simulator and add or remove bodies in the simulation
 * @date 2026-04-29
 *  
 */

#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "data_structures.h"

#define UI_MAX_INPUT_LEN 32
#define UI_FIELD_COUNT 8

/**
 * @brief enum structure that represents all the fields of the following panel structure
 * 
 */

typedef enum {
    FIELD_NAME = 0,
    FIELD_MASS,
    FIELD_X,
    FIELD_Y,
    FIELD_VX,
    FIELD_VY,
    FIELD_RADIUS,
    FIELD_COLOR,
} ui_field_e ;

/**
 * @brief Data structure to represent a panel which the user can interact with to add a body to the list of bodies
 * 
 */

typedef struct {
    bool is_open;       // is the panel displayed ?
    int active_field;   // which field is currently active (0...6)
    char inputs[UI_FIELD_COUNT][UI_MAX_INPUT_LEN]; // text written in each field
    char error_msg[64];   // error message to display
} ui_panel_t ;

/**
 * @brief Initialize the panel (to be called once at the start)
 * 
 * @param panel is a pointer towards a struct panel where the user will be able to type some text
 */

void ui_panel_init(ui_panel_t* panel);

/**
 * @brief Open the panel and empty fields
 * 
 * @param panel is a pointer towards a struct panel where the user will be able to enter some text
 */

void ui_panel_open(ui_panel_t* panel);

/**
 * @brief Draw and interactions with the panel
 * 
 * @param panel is a pointer towards a struct panel where the user will be able to type some text
 * @param bodies_list is a pointer towards the list of bodies
 * @return is a boolean that returns true if the user added a new body
 */

bool ui_panel_update_and_draw(ui_panel_t* panel, generic_list_t* bodies_list);

#endif