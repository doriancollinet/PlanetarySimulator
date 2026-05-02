#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "ui.h"
#include "data_structures.h"

// Labels for each field

static const char* FIELD_LABELS[UI_FIELD_COUNT] = {
    "Name",
    "Mass (kg)      [ex. 5.972e24]",
    "Position X (m) [ex. 1.496e11]",
    "Position Y (m) [ex. 0]",
    "Velocity X (m/s) [ex. 0]",
    "Velocity Y (m/s) [ex. 29780]",
    "Radius (m)     [ex. 6.378e6]",
    "Color [red/blue/green/orange/yellow/purple/white/gray]"
};

static const struct { const char* name; Color color; } COLOR_TABLE[] = {
    {"red",     RED},
    {"blue",    BLUE},
    {"green",   GREEN},
    {"orange",  ORANGE},
    {"yellow",  YELLOW},
    {"purple",  PURPLE},
    {"white",   WHITE},
    {"gray",    GRAY},
};
static const int COLOR_TABLE_SIZE = 8;

void ui_adding_panel_init(ui_adding_panel_t* panel) {
    panel->is_open = false;
    panel->active_field = 0;
    panel->error_msg[0] = '\0';
    for (int i = 0; i < UI_FIELD_COUNT; i++)
        panel->inputs[i][0] = '\0';
}

void ui_adding_panel_open(ui_adding_panel_t* panel) {
    panel->is_open = true;
    panel->active_field = 0;
    panel->error_msg[0] = '\0';
    for (int i = 0; i < UI_FIELD_COUNT; i++)
        panel->inputs[i][0] = '\0';
}

// -----------------------------------------------------------------------
// Draws an input field and handles keyboard input if active
// Returns true if the user has clicked on it
// -----------------------------------------------------------------------
static bool draw_input_field(ui_adding_panel_t* panel, int field_index,
                             int x, int y, int w, int h, bool is_active)
{
    Rectangle rect = { (float)x, (float)y, (float)w, (float)h };
    Vector2 mouse = GetMousePosition();

    // Field background
    Color bg    = is_active ? (Color){40, 40, 80, 255} : (Color){30, 30, 30, 255};
    Color border= is_active ? SKYBLUE : GRAY;
    DrawRectangleRec(rect, bg);
    DrawRectangleLinesEx(rect, 2.0f, border);

    // Text + blinking cursor
    char display[UI_MAX_INPUT_LEN + 2];
    if (is_active && ((int)(GetTime() * 2) % 2 == 0))
        snprintf(display, sizeof(display), "%s|", panel->inputs[field_index]);
    else
        snprintf(display, sizeof(display), "%s", panel->inputs[field_index]);

    DrawText(display, x + 8, y + h/2 - 10, 20, WHITE);

    // Keyboard input if active field
    if (is_active) {
        // Printable characters
        int c;
        while ((c = GetCharPressed()) != 0) {
            int len = strlen(panel->inputs[field_index]);
            // Are accepted numbers, '.', '-', 'e', 'E', '+'
            if (len < UI_MAX_INPUT_LEN - 1 &&
                (c >= 32 && c <= 126)) {
                panel->inputs[field_index][len]     = (char)c;
                panel->inputs[field_index][len + 1] = '\0';
            }
        }
        // Backspace
        if (IsKeyPressed(KEY_BACKSPACE)) {
            int len = strlen(panel->inputs[field_index]);
            if (len > 0) panel->inputs[field_index][len - 1] = '\0';
        }
    }

    // Click on this field ?
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
           CheckCollisionPointRec(mouse, rect);
}


// -----------------------------------------------------------------------
// Draw a button, returns true if clicked
// -----------------------------------------------------------------------
static bool draw_button(const char* label, int x, int y, int w, int h, Color col) {
    Rectangle rect = { (float)x, (float)y, (float)w, (float)h };
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, rect);

    Color bg = hovered ? (Color){col.r+40, col.g+40, col.b+40, 255} : col;
    DrawRectangleRec(rect, bg);
    DrawRectangleLinesEx(rect, 2.0f, WHITE);

    int text_w = MeasureText(label, 20);
    DrawText(label, x + (w - text_w)/2, y + h/2 - 10, 20, WHITE);

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// -----------------------------------------------------------------------
// Validate fields and create the body. Returns true if error.
// -----------------------------------------------------------------------
static body_t* try_create_body(ui_adding_panel_t* panel) {
    // Check that fields are not empty
    for (int i = 0; i < UI_FIELD_COUNT; i++) {
        if (strlen(panel->inputs[i]) == 0) {
            snprintf(panel->error_msg, sizeof(panel->error_msg),
                     "Error: field '%s' is empty.", FIELD_LABELS[i]);
            return NULL;
        }
    }

    float mass, x, y, vx, vy, radius;
    // sscanf manages "1.5e24", "-3.2", etc.
    if (sscanf(panel->inputs[FIELD_MASS],   "%f", &mass)   != 1 ||
        sscanf(panel->inputs[FIELD_X],      "%f", &x)      != 1 ||
        sscanf(panel->inputs[FIELD_Y],      "%f", &y)      != 1 ||
        sscanf(panel->inputs[FIELD_VX],     "%f", &vx)     != 1 ||
        sscanf(panel->inputs[FIELD_VY],     "%f", &vy)     != 1 ||
        sscanf(panel->inputs[FIELD_RADIUS], "%f", &radius) != 1) {
        snprintf(panel->error_msg, sizeof(panel->error_msg),
                 "Error: invalid number in a field.");
        return NULL;
    }
    if (mass <= 0 || radius <= 0) {
        snprintf(panel->error_msg, sizeof(panel->error_msg),
                 "Error: mass and radius must be > 0.");
        return NULL;
    }

    Color color1 = WHITE;
    bool found = false;
    for (int i = 0; i < COLOR_TABLE_SIZE; i++) {
        if (strcmp(panel->inputs[FIELD_COLOR], COLOR_TABLE[i].name) == 0) {
            color1 = COLOR_TABLE[i].color;
            found = true;
            break;
        }
    }
    if (!found) {
        snprintf(panel->error_msg, sizeof(panel->error_msg), "Error: unknown color. Use red/blue/green/orange...");
        return NULL;
    }

    // Allocate the body and its name on the heap (lifetime = the entire simulation)
    body_t* new_body = (body_t*)malloc(sizeof(body_t));
    char*   name_copy = (char*)malloc(strlen(panel->inputs[FIELD_NAME]) + 1);
    if (!new_body || !name_copy) {
        free(new_body); free(name_copy);
        snprintf(panel->error_msg, sizeof(panel->error_msg), "Error: malloc failed.");
        return NULL;
    }
    strcpy(name_copy, panel->inputs[FIELD_NAME]);

    ds_body_init_from_raw(new_body, name_copy, mass, x, y, vx, vy, radius, color1);
    return new_body;
}

// -----------------------------------------------------------------------
// Main function : update + draw of the panel
// -----------------------------------------------------------------------
bool ui_adding_panel_update_and_draw(ui_adding_panel_t* panel, generic_list_t* bodies_list) {
    if (!panel->is_open) return false;

    // Dimensions of the panel (centered on the screen)
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    int pw = 600, ph = 650;
    int px = (sw - pw) / 2;
    int py = (sh - ph) / 2;

    // Semi-transparent background
    DrawRectangle(0, 0, sw, sh, (Color){0, 0, 0, 160});

    // Background of the panel
    DrawRectangle(px, py, pw, ph, (Color){20, 20, 40, 255});
    DrawRectangleLinesEx((Rectangle){px, py, pw, ph}, 2.0f, SKYBLUE);

    // Title
    DrawText("Add a new body", px + 20, py + 15, 24, SKYBLUE);
    DrawLine(px + 10, py + 48, px + pw - 10, py + 48, GRAY);

    // Input fields
    int field_x = px + 20;
    int field_w = pw - 40;
    int field_h = 36;
    int start_y = py + 60;
    int spacing = 62;

    for (int i = 0; i < UI_FIELD_COUNT; i++) {
        int fy = start_y + i * spacing;
        DrawText(FIELD_LABELS[i], field_x, fy, 18, LIGHTGRAY);
        bool clicked = draw_input_field(panel, i,
                                        field_x, fy + 20,
                                        field_w, field_h,
                                        panel->active_field == i);
        if (clicked) panel->active_field = i;
    }

    // Tab navigation between fields
    if (IsKeyPressed(KEY_TAB)) {
        panel->active_field = (panel->active_field + 1) % UI_FIELD_COUNT;
    }

    // Buttons
    int btn_y = py + ph - 55;
    bool confirmed = draw_button("Add body", px + 20,      btn_y, 180, 40,
                                 (Color){0, 120, 60, 255});
    bool cancelled = draw_button("Cancel",   px + pw - 200, btn_y, 180, 40,
                                 (Color){120, 30, 30, 255});

    // Keyboard shortcuts
    if (IsKeyPressed(KEY_ENTER))  confirmed = true;
    if (IsKeyPressed(KEY_ESCAPE)) cancelled = true;

    // Error message
    if (strlen(panel->error_msg) > 0)
        DrawText(panel->error_msg, px + 20, btn_y - 30, 18, RED);

    // Processing
    if (confirmed) {
        body_t* new_body = try_create_body(panel);
        if (new_body) {
            ds_bodies_list_append(bodies_list, new_body);
            panel->is_open = false;
            return true;  // body added
        }
        // otherwise error_msg is full, the panel stays open
    }
    if (cancelled) {
        panel->is_open = false;
    }

    return false;
}