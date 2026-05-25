/**
 * @file rendering.h
 * @author Dorian
 * @brief Here we implement the managment of rendering for the simulation.
 * @date 2026-05-05
 * 
 */

#ifndef RE_H
#define RE_H

#include <stdio.h>

#include "raylib.h"
#include "generic_queue.h"
#include "list.h"
#include "data_structures.h"
#include "physics.h"
#include "ui.h"

/**
 * @brief Structure representing a text cursor to render lines of text easily on the screen.
 * 
 */
typedef struct {
    int x;
    int y;
    int fontSize;
} TextCursor;

/**
 * @brief Draws the trail of a celestial body.
 * 
 * @param pbody Pointer to the body for which to draw the trail.
 * @param extrapolation_time Time to extrapolate current position.
 */
void re_draw_trail_body(body_t* pbody, float extrapolation_time);

/**
 * @brief Draws the trails of all celestial bodies.
 * 
 * @param pbodies Pointer to the list of bodies for which to draw trails.
 */
void re_draw_trail(generic_list_t* pbodies, float extrapolation_time);

/**
 * @brief Prints the trail of a celestial body to the console (for debugging purposes).
 * 
 * @param pbody Pointer to the body for which to print the trail.
 */
void print_trail(body_t* pbody);

/**
 * @brief Returns the text representation of the application state.
 * 
 * @param state The application state.
 * @return <const char*> The text representation of the application state.
 */
const char* re_text_state(AppState state);

/**
 * @brief Draws a line of text on the screen.
 * 
 * @param text The text to draw.
 * @param cursor The text cursor.
 * @param color The color of the text.
 */
void re_draw_line(const char* text, TextCursor* cursor, Color color);

/**
 * @brief Draws all the text on the screen.
 * 
 * @param pbodies Pointer to the list of bodies.
 * @param p0 Initial momentum vector.
 * @param E0 Initial energy.
 * @param total_time Total simulation elapsed time.
 * @param multiplier Time multiplier for the simulation.
 * @param timestep Current timestep of the simulation.
 * @param trail_length Current length of the trails.
 * @param state Current state of the application.
 * @param states Pointer to the stack of application states.
 * @param target Pointer to the currently targeted body.
 */
void re_draw_text(generic_list_t* pbodies, Vector2 p0, double E0, double total_time, simulation_config_t* config, generic_stack_t* states, body_t* target,ui_info_panel_t* info_panel, float effective_step);

/**
 * @brief Draws all 2D elements of the simulation (bodies and trails).
 * 
 * @param pbodies Pointer to the list of bodies.
 * @param camera The camera (from raylib) used for drawing.
 * @param extrapolation_time Time to extrapolate current position.
 */
void re_draw2D_elts(generic_list_t* pbodies, Camera2D camera, float extrapolation_time);

/**
 * @brief Calculates the render radius of a body in world space (meters) based on zoom.
 * @param camera The camera (for zoom level).
 * @param b The body to calculate the radius for.
 * @return The visual radius in meters.
 */
float re_get_render_radius(Camera2D camera, body_t* b);

/**
 * @brief Handles zooming and panning of the camera.
 * 
 * @param camera Pointer to the camera structure.
 * @param zoomSpeed Speed of the zoom.
 */
void re_zoom_and_pan(Camera2D* camera, float zoomSpeed);


/**
 * @brief  Handles fullscreen mode switching.
 * 
 * @param camera Pointer to the camera structure.
 */
void re_fullscreen(Camera2D* camera);

#endif