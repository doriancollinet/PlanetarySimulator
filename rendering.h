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

typedef struct {
    int x;
    int y;
    int fontSize;
} TextCursor;

void re_draw_trail_body(body_t* pbody);

void re_draw_trail(generic_list_t* pbodies);

void print_trail(body_t* pbody);

const char* re_text_state(AppState state);

void re_draw_line(const char* text, TextCursor* cursor, Color color);

void re_draw_text(generic_list_t* pbodies, Vector2 p0, double E0, float total_time, float multiplier, float timestep, int trail_length, AppState state);

#endif