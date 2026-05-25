/**
 * @file ui.h
 * @brief Here we implement the user interface so we can interact with the simulator and add or remove bodies in the simulation
 * @date 2026-04-29
 *  
 */

#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "data_structures.h"
#include "generic_stack.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#define UI_MAX_INPUT_LEN 32          // max number of characters in the adding panel
#define UI_FIELD_COUNT 8             // amount of fields in the adding panel
#define UI_INFO_PANEL_W  320         // width of the info panel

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
} ui_adding_panel_t ;

/**
 * @brief Data structure to represent a panel which the user can interact with to get and modifiy information about the selected body or to delete it
 */
typedef struct {
    bool     is_open;
    body_t*  selected;      // Currently selected body (NULL = none)
    bool     edit_mode;     // true = displays editable fields
    int      active_field;
    char     inputs[UI_FIELD_COUNT][UI_MAX_INPUT_LEN];
    char     error_msg[64];
} ui_info_panel_t;

/**
 * @brief Initialize the adding panel (to be called once at the start)
 * 
 * @param panel is a pointer towards a struct panel where the user will be able to type some text
 */
void ui_adding_panel_init(ui_adding_panel_t* panel);

/**
 * @brief Open the panel and empty fields
 * 
 * @param panel is a pointer towards a struct ui_adding_panel where the user will be able to enter some text
 */
void ui_adding_panel_open(ui_adding_panel_t* panel);

/**
 * @brief Draw the adding panel and manages interactions with it
 * 
 * @param panel is a pointer towards a struct panel where the user will be able to type some text
 * @param bodies_list is a pointer towards the list of bodies
 * @param states if the stack of simulation states.
 * @return is a boolean that returns true if the user added a new body
 */
bool ui_adding_panel_update_and_draw(ui_adding_panel_t* panel, generic_list_t* bodies_list, generic_stack_t* states);

/**
 * @brief Initialize the info panel (to be called once at the start)
 * 
 * @param panel is a pointer towards a struct ui_info_panel where the user will be able to see information of modify, modify them or delete it
 */
void ui_info_panel_init(ui_info_panel_t* panel);

/**
 * @brief Displays the tooltip while the mouse is hover a body and opens the info panel when clicked
 *        Does nothing if the adding panel or the info panel is open
 *        Must be called at each frame * 
 * @param bodies_list the list of all simulated bodies
 * @param camera the camera from Raylib.
 * @param info_panel UI_info_panel
 * @param adding_panel_open bool : is the adding panel open ?
 * @param states the stack of simulation states.
 * @param target the targetted body
 * @param extrapolation_time time not calculated yet but bodies are rendered accordingly.
 */
void ui_hover_and_click(generic_list_t* bodies_list, Camera2D camera,
                        ui_info_panel_t* info_panel, bool adding_panel_open, generic_stack_t* states, body_t* target, float extrapolation_time);

/**
 * @brief delete a body from the list
 * 
 * @param bodies_list the list of bodies.
 * @param b The body to be deleted
 * @param panel ui_info_panel
 * @param states the stack of states
 * @param target the targetted body.
 * @return true if it all went well
 * @return false 
 */
bool ui_body_delete(generic_list_t* bodies_list, body_t* b, ui_info_panel_t* panel, generic_stack_t* states, body_t** target);

/**
 * @brief Draw the info panel and manages interactions with it
 * @param panel is a pointer towards a struct ui_info_panel
 * @param bodies_list is a pointer towards the list of bodies
 * @param targetted is a pointer towards a boolean indicating whether a body is being targeted
 * @param target is a pointer to pointer towards the body that is currently being targeted
 * @return true si le corps sélectionné vient d'être supprimé.
 */
bool ui_info_panel_update_and_draw(ui_info_panel_t* panel, generic_list_t*  bodies_list, body_t** target, int trail_length, AppState state, generic_stack_t* states);

#endif