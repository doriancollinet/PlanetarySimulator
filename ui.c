#include "ui.h"
#include "rendering.h"



// Labels for each field

static const char* FIELD_LABELS[UI_FIELD_COUNT] = {
    "Name",
    "Mass (kg)      [ex. 5.972e24]",
    "Position X (m) [ex. 1.496e11]",
    "Position Y (m) [ex. 0]",
    "Velocity X (m/s) [ex. 0]",
    "Velocity Y (m/s) [ex. 29780]",
    "Radius (m)     [ex. 6.378e6]",
    "Color [R,G,B or red/blue/green/orange/yellow/purple/white/gray]"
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


/* ======================================================================
   HELP FUNCTIONS
   ====================================================================== */

static bool colors_equals(Color c1, Color c2) {
    if (c1.r==c2.r && c1.g==c2.g && c1.b == c2.b) {
        return true;
    } else { return false; }
}

// -----------------------------------------------------------------------
// Draws an input field, returns true if clicked
// -----------------------------------------------------------------------
static bool draw_input_field(char* buf, int x, int y, int w, int h, bool is_active)
{
    Rectangle rect = { (float)x, (float)y, (float)w, (float)h };
    Vector2 mouse = GetMousePosition();

    Color bg     = is_active ? (Color){40, 40, 80, 255} : (Color){30, 30, 30, 255};
    Color border = is_active ? SKYBLUE : GRAY;
    DrawRectangleRec(rect, bg);
    DrawRectangleLinesEx(rect, 2.0f, border);

    char display[UI_MAX_INPUT_LEN + 2];
    if (is_active && ((int)(GetTime() * 2) % 2 == 0))
        snprintf(display, sizeof(display), "%s|", buf);
    else
        snprintf(display, sizeof(display), "%s",  buf);

    DrawText(display, x + 8, y + h/2 - 10, 20, WHITE);

    if (is_active) {
        int c;
        while ((c = GetCharPressed()) != 0) {
            int len = strlen(buf);
            if (len < UI_MAX_INPUT_LEN - 1 && c >= 32 && c <= 126) {
                buf[len]     = (char)c;
                buf[len + 1] = '\0';
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            int len = strlen(buf);
            if (len > 0) buf[len - 1] = '\0';
        }
    }

    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
           CheckCollisionPointRec(mouse, rect);
}

// -----------------------------------------------------------------------
// Draws a button, returns true if clicked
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


/* ======================================================================
   THE ADDING BODY PANEL
   ====================================================================== */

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
// Validates fields and creates the body. Returns NULL if error.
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
    // sscanf manages "1.5e24", "-3.2", etc. without any problem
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
    int r, g, b;

    for (int i = 0; i < COLOR_TABLE_SIZE; i++) {
        if (strcmp(panel->inputs[FIELD_COLOR], COLOR_TABLE[i].name) == 0) {
            color1 = COLOR_TABLE[i].color;
            found = true;
            break;
        }
    }
    if (!found && sscanf(panel->inputs[FIELD_COLOR], "%d,%d,%d", &r, &g, &b) == 3) {
        color1 = (Color){(unsigned char)r, (unsigned char)g, (unsigned char)b, 255};
        found = true;
    }

    if (!found) {
        snprintf(panel->error_msg, sizeof(panel->error_msg), "Error: use red/blue/green/orange... or R,G,B");
        return NULL;
    }

    // Allocates the body and its name on the heap (lifetime = the entire simulation)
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
// Main function : update + draw of the adding panel
// -----------------------------------------------------------------------
bool ui_adding_panel_update_and_draw(ui_adding_panel_t* panel, generic_list_t* bodies_list, generic_stack_t* states) {
    if (!panel->is_open) return false;
    void* trash;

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
        bool clicked = draw_input_field(panel->inputs[i],
                                field_x, fy + 20,
                                field_w, field_h,
                                panel->active_field == i);
        if (clicked) panel->active_field = i;
    }

    // Tab navigation between fields
    if (!IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_TAB)) {
        panel->active_field = (panel->active_field + 1) % UI_FIELD_COUNT;
    }

    if (IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_TAB)) {
        panel->active_field = (panel->active_field - 1 + UI_FIELD_COUNT) % UI_FIELD_COUNT;
    }

    // Buttons
    int btn_y = py + ph - 55;
    bool confirmed = draw_button("Add body", px + 20,      btn_y, 180, 40,
                                 (Color){0, 120, 60, 255});
    bool cancelled = draw_button("Cancel",   px + pw - 200, btn_y, 180, 40,
                                 (Color){120, 30, 30, 255});

    // Keyboard shortcuts
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))  confirmed = true;

    // Error message
    if (strlen(panel->error_msg) > 0)
        DrawText(panel->error_msg, px + 20, btn_y - 30, 18, RED);

    // Processing
    if (confirmed) {
        body_t* new_body = try_create_body(panel);
        if (new_body) {
            ds_bodies_list_append(bodies_list, new_body);
            panel->is_open = false;
            generic_stack_pop(states, &trash);
            return true;  // body added
        }
        // otherwise error_msg is full, the panel stays open
    }
    if (cancelled) {
        panel->is_open = false;
        generic_stack_pop(states, &trash);
    }

    return false;
}


/* ======================================================================
   THE INFO BODY PANEL
   ====================================================================== */

   void ui_info_panel_init(ui_info_panel_t* panel)
{
    panel->is_open      = false;
    panel->selected     = NULL;
    panel->edit_mode    = false;
    panel->active_field = 0;
    panel->error_msg[0] = '\0';
    for (int i = 0; i < UI_FIELD_COUNT; i++) panel->inputs[i][0] = '\0';
}

// Fill the fields of the info panel with the current characteristics of the body
static void fill_inputs_from_body(ui_info_panel_t* panel, const body_t* b)
{
    snprintf(panel->inputs[FIELD_NAME],   UI_MAX_INPUT_LEN, "%s", b->name);
    snprintf(panel->inputs[FIELD_MASS],   UI_MAX_INPUT_LEN, "%g", b->mass);
    snprintf(panel->inputs[FIELD_X],      UI_MAX_INPUT_LEN, "%g", b->pos.x);
    snprintf(panel->inputs[FIELD_Y],      UI_MAX_INPUT_LEN, "%g", b->pos.y);
    snprintf(panel->inputs[FIELD_VX],     UI_MAX_INPUT_LEN, "%g", b->vel.x);
    snprintf(panel->inputs[FIELD_VY],     UI_MAX_INPUT_LEN, "%g", b->vel.y);
    snprintf(panel->inputs[FIELD_RADIUS], UI_MAX_INPUT_LEN, "%g", b->radius);

    panel->inputs[FIELD_COLOR][0] = '\0'; //reset
    bool found = false;
    for (int i=0; i < COLOR_TABLE_SIZE; i++) {
        if (colors_equals(COLOR_TABLE[i].color,b->color)) {
            snprintf(panel->inputs[FIELD_COLOR], UI_MAX_INPUT_LEN,
                     "%s", COLOR_TABLE[i].name);
            found = true;
            break;
        }
    }
    if (!found) {
        snprintf(panel->inputs[FIELD_COLOR], UI_MAX_INPUT_LEN, "%d,%d,%d", b->color.r, b->color.g, b->color.b);
    }
}

// Applies modifications to the body. Returns false if error.
static bool try_apply_edit(ui_info_panel_t* panel)
{
    for (int i = 0; i < UI_FIELD_COUNT; i++) {
        if (strlen(panel->inputs[i]) == 0) {
            snprintf(panel->error_msg, sizeof(panel->error_msg),
                     "Error: field '%s' is empty.", FIELD_LABELS[i]);
            return false;
        }
    }

    float mass, x, y, vx, vy, radius;
    if (sscanf(panel->inputs[FIELD_MASS],   "%f", &mass)   != 1 ||
        sscanf(panel->inputs[FIELD_X],      "%f", &x)      != 1 ||
        sscanf(panel->inputs[FIELD_Y],      "%f", &y)      != 1 ||
        sscanf(panel->inputs[FIELD_VX],     "%f", &vx)     != 1 ||
        sscanf(panel->inputs[FIELD_VY],     "%f", &vy)     != 1 ||
        sscanf(panel->inputs[FIELD_RADIUS], "%f", &radius) != 1) {
        snprintf(panel->error_msg, sizeof(panel->error_msg),
                 "Error: invalid number in a field.");
        return false;
    }

    Color color1 = WHITE;
    bool  found  = false;
    int r, g, b;

    for (int i = 0; i < COLOR_TABLE_SIZE; i++) {
        if (strcmp(panel->inputs[FIELD_COLOR], COLOR_TABLE[i].name) == 0) {
            color1 = COLOR_TABLE[i].color;
            found  = true;
            break;
        }
    }

    if (!found && sscanf(panel->inputs[FIELD_COLOR], "%d,%d,%d", &r, &g, &b) == 3) {
        color1 = (Color){(unsigned char)r, (unsigned char)g, (unsigned char)b, 255};
        found = true;
    }

    if (!found) {
        snprintf(panel->error_msg, sizeof(panel->error_msg),
                 "Unknown color -> red/blue/green/orange/yellow/purple/white/gray");
        return false;
    }

    body_t* bo = panel->selected;

    // New name : allocation of a copy on the heap
    if (strcmp(bo->name, panel->inputs[FIELD_NAME]) != 0) {
        char* new_name = (char*)malloc(strlen(panel->inputs[FIELD_NAME]) + 1);
        if (new_name) { 
            strcpy(new_name, panel->inputs[FIELD_NAME]); 
            free(bo->name); // On libère l'ancien nom avant de le remplacer
            bo->name = new_name; 
        }
    }
    bo->mass    = mass;
    bo->pos.x   = x;       bo->pos.y  = y;
    bo->vel.x   = vx;      bo->vel.y  = vy;
    bo->radius  = radius;
    bo->color   = color1;
    return true;
}

// Manages interactions between the user mouse and the bodies
void ui_hover_and_click(generic_list_t* bodies_list, Camera2D camera,
                        ui_info_panel_t* info_panel, bool adding_panel_open, generic_stack_t* states, body_t* target, float extrapolation_time)
{
    // Do not interfere when another panel is already in editon mode
    if (adding_panel_open) return;
    if (info_panel->is_open && info_panel->edit_mode) return;

    Vector2 mouse = GetMousePosition();

    // If KEY_I/TAB is pressed, the info panel opens on a the first body of the list
    if ((IsKeyPressed(KEY_I) || IsKeyPressed(KEY_TAB)) && !info_panel->is_open) {
        generic_list_elmt_t* elem = generic_list_tail(bodies_list);
        if (elem != NULL) {
            info_panel->is_open      = true;
            if (target != NULL) info_panel->selected = target;
            else info_panel->selected = (body_t*)generic_list_data(elem);
            info_panel->edit_mode    = false;
            info_panel->error_msg[0] = '\0';
            generic_stack_push(states, (void*)APP_INFO);
        }
        return;
    }

    //If KEY_tab is pressed and the panel is open, it switches to the next body
    if (IsKeyPressed(KEY_TAB) && !IsKeyDown(KEY_LEFT_SHIFT) && info_panel->is_open && !info_panel->edit_mode) {
         generic_list_elmt_t* elem = generic_list_head(bodies_list);
         while (elem != NULL) {
             if ((body_t*)generic_list_data(elem) == info_panel->selected) {
                 elem = generic_list_next(elem);
                 if (elem != NULL) {
                    info_panel->selected = (body_t*)generic_list_data(elem);
                 } else {
                    info_panel->selected = (body_t*)generic_list_data(generic_list_head(bodies_list));
                 }
                 break;
             }
             elem = generic_list_next(elem);
         }
         return;
    }

    //If shift+tab is pressed and the panel is open, it switches to the previous body
    if (IsKeyPressed(KEY_TAB) && IsKeyDown(KEY_LEFT_SHIFT) && info_panel->is_open && !info_panel->edit_mode) { // AZERTY keyboard, for QWERTY use KEY_A
         generic_list_elmt_t* elem = generic_list_head(bodies_list);
         generic_list_elmt_t* prev = NULL;
         while (elem != NULL) {
             if ((body_t*)generic_list_data(elem) == info_panel->selected) {
                 if (prev != NULL) {
                    info_panel->selected = (body_t*)generic_list_data(prev);
                 } else {
                    // Go to the end of the list
                    generic_list_elmt_t* tail = generic_list_tail(bodies_list);
                    if (tail != NULL) {
                        info_panel->selected = (body_t*)generic_list_data(tail);
                    }
                 }
                 break;
             }
             prev = elem;
             elem = generic_list_next(elem);
         }
         return;
    }
    // Ignores the clicks in the area of the info panel
    int sw        = GetScreenWidth();
    int panel_x   = sw - UI_INFO_PANEL_W - 10;
    bool on_panel = info_panel->is_open && (mouse.x >= panel_x);
    if (on_panel) return;
    
    generic_list_elmt_t* elem = generic_list_head(bodies_list);
    for (; elem != NULL; elem = generic_list_next(elem)) {
        body_t* b = (body_t*)generic_list_data(elem);

        Vector2 renderPos = ph_get_extrapolated_position(b, extrapolation_time);
        /* Position on the screen of the center of the body */
        Vector2 screen_pos  = GetWorldToScreen2D(renderPos, camera);
        /* Render radius in pixels */
        float screen_r = re_get_render_radius(camera, b) * camera.zoom;
        float   hit_r       = fmaxf(screen_r, 10.0f);

        if (!CheckCollisionPointCircle(mouse, screen_pos, hit_r)) continue;

        // Hovering : displaying of the tooltip
        const char* label = b->name;
        int tw   = MeasureText(label, 18);
        int tx   = (int)screen_pos.x + (int)hit_r + 6;
        int ty   = (int)screen_pos.y - 14;
        // Shifts the tooltip if it exits the screen
        if (tx + tw + 12 > panel_x) tx = (int)screen_pos.x - tw - 18;

        DrawRectangle(tx - 5, ty - 4, tw + 10, 26, (Color){0, 0, 0, 180});
        DrawRectangleLinesEx((Rectangle){tx-5, ty-4, tw+10, 26}, 1.0f, b->color);
        DrawText(label, tx, ty, 18, WHITE);

        // Left click : opens the info panel
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            info_panel->is_open      = true;
            info_panel->selected     = b;
            info_panel->edit_mode    = false;
            info_panel->error_msg[0] = '\0';
            generic_stack_push(states, (void*)APP_INFO);
        }
        break; // One body at once
    }
}

bool ui_body_delete(generic_list_t* bodies_list, body_t* b, ui_info_panel_t* panel, generic_stack_t* states, body_t** target) {
    // looks for the previous element in the bodies list
    void* trash;
    generic_list_elmt_t *prev = NULL;
    generic_list_elmt_t *elem = generic_list_head(bodies_list);
    void *data;
    while (elem != NULL)
    {
        if ((body_t *)generic_list_data(elem) == b)
        {
            ds_trail_destroy(b);
            free(b->name);
            free(b);
            generic_list_rem_next(bodies_list, prev, &data);

            if (prev != NULL)
                panel->selected = (body_t *)generic_list_data(prev);
            else if (generic_list_size(bodies_list) > 0)
                panel->selected = (body_t *)generic_list_data(generic_list_head(bodies_list));
            else
            {
                panel->is_open = false;
                panel->selected = NULL;
                generic_stack_pop(states, &trash);
            }
            if (b == *target)
                *target = panel->selected;
            return true;
        }
        prev = elem;
        elem = generic_list_next(elem);
    }
    return false;
}

// -----------------------------------------------------------------------
// Main function : update + draw of the info panel
// -----------------------------------------------------------------------
bool ui_info_panel_update_and_draw(ui_info_panel_t* panel, generic_list_t*  bodies_list, body_t** target, int trail_length, AppState state, generic_stack_t* states) {
    if (!panel->is_open || panel->selected == NULL) return false;
    void* trash;

    body_t* b  = panel->selected;
    int sw     = GetScreenWidth();
    int sh     = GetScreenHeight();
    int pw     = UI_INFO_PANEL_W;
    int px     = sw - pw - 10;
    int py     = 10;
    int ph     = sh - 20;

    // Background of the panel
    DrawRectangle(px, py, pw, ph, (Color){18, 18, 38, 235});
    DrawRectangleLinesEx((Rectangle){px, py, pw, ph}, 2.0f, b->color);

    // Header
    DrawCircle(px + 26, py + 30, 11, b->color);
    DrawText(b->name, px + 46, py + 19, 22, WHITE);
    DrawLine(px + 10, py + 52, px + pw - 10, py + 52, GRAY);

    // Display mode
    if (!panel->edit_mode) {
        int tx = px + 14;
        int ty = py + 64;
        int ls = 48; // vertical spacing between fields

        // scalar speed of the body
        float speed = sqrtf(b->vel.x * b->vel.x + b->vel.y * b->vel.y);
        
        // all characteristics of the body
        char vals[7][32];
        snprintf(vals[0], 32, "%g",   b->mass);
        snprintf(vals[1], 32, "%g",   b->pos.x);
        snprintf(vals[2], 32, "%g",   b->pos.y);
        snprintf(vals[3], 32, "%g",   b->vel.x);
        snprintf(vals[4], 32, "%g",   b->vel.y);
        snprintf(vals[5], 32, "%.1f", speed);
        snprintf(vals[6], 32, "%g",   b->radius);

        const char* labels[7] = {
            "Mass (kg)", "Pos X (m)", "Pos Y (m)",
            "Vel X (m/s)", "Vel Y (m/s)", "Speed (m/s)", "Radius (m)"
        };

        for (int i = 0; i < 7; i++) {
            DrawText(labels[i], tx, ty + i*ls,      16, LIGHTGRAY);
            DrawText(vals[i],   tx, ty + i*ls + 20, 19, WHITE);
        }

        // buttons
        int btn_y = py + ph - 160;

        if (draw_button("Edit", px + 14, btn_y, pw - 28, 40,
                        (Color){0, 100, 160, 255})) {
            panel->edit_mode    = true;
            panel->active_field = 0;
            panel->error_msg[0] = '\0';
            fill_inputs_from_body(panel, b);
            generic_stack_push(states, (void*)APP_EDITTING);
        }
        //Also open it if the user presses E
        if (IsKeyPressed(KEY_E) && panel->is_open && (state == APP_INFO || state == APP_PAUSED)) {
            panel->edit_mode    = true;
            panel->active_field = 0;
            panel->error_msg[0] = '\0';
            fill_inputs_from_body(panel, b);
            generic_stack_push(states, (void*)APP_EDITTING);
        }

        if (draw_button("Delete", px + 14, btn_y + 50, pw - 28, 40,
                        (Color){160, 30, 30, 255}) || (IsKeyPressed(KEY_DELETE))) {
        ui_body_delete(bodies_list, b, panel, states, target);
        }

        if (draw_button("Close", px + 14, btn_y + 100, pw - 28, 40,
                        (Color){55, 55, 55, 255})) {
            panel->is_open = false;
            generic_stack_pop(states, &trash);
        }

        if (draw_button("Target", px + 14, btn_y + -80, pw - 28, 40, (Color){0, 100, 160, 255})) {
            *target = panel->selected;
        }

        double time=0;
        if (GetTime()-time>0.2 && b->trail_state==TRAIL_NO && draw_button("No trail", px + 14, btn_y + -130, pw - 28, 40,(Color){160, 30, 30, 255})) {
            b->trail_length = trail_length;
            b->trail_state = TRAIL_BASIC;
            generic_queue_init(&(b->trail),NULL,NULL,NULL);
            time = GetTime();
        } else if (GetTime()-time>0.2 && b->trail_state==TRAIL_BASIC && draw_button("Basic trail", px + 14, btn_y + -130, pw - 28, 40,(Color){0, 100, 160, 255})) {
            b->trail_state = TRAIL_CUSTOM;
            time = GetTime();

        } else if (b->trail_state==TRAIL_CUSTOM) {
            if (GetTime()-time>0.2 && draw_button("Custom trail", px + 14, btn_y + -130, (pw - 28)/2, 40,(Color){0, 120, 60, 255})) {
                b->trail_state = TRAIL_NO;
                ds_trail_destroy(b);
                b->trail_length = 0;
                time = GetTime();
            }
            if (draw_button("+", px + 20 + (pw-28)/2, btn_y + -130, (pw - 28)/4 -20, 40,(Color){0, 120, 60, 255})) b->trail_length+=50;
            if (draw_button("-", px + 80 + (pw-28)/2, btn_y + -130, (pw - 28)/4 -20, 40,(Color){160, 30, 30, 255})) {
                if (b->trail_length>50) b->trail_length-=50;
                else if (b->trail_length<=50 && b->trail_length>10) b->trail_length-=10;
            }
        }
        

    // Edition mode
    } else {
        int field_x = px + 14;
        int field_w = pw - 28;
        int field_h = 28;
        int start_y = py + 62;
        int spacing = 50;

        for (int i = 0; i < UI_FIELD_COUNT; i++) {
            int fy = start_y + i * spacing;
            DrawText(FIELD_LABELS[i], field_x, fy, 13, LIGHTGRAY);
            bool clicked = draw_input_field(panel->inputs[i],
                                field_x, fy + 16,
                                field_w, field_h,
                                panel->active_field == i);
            if (clicked) panel->active_field = i;
        }

        if (!IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_TAB))
            panel->active_field = (panel->active_field + 1) % UI_FIELD_COUNT;
        if (IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_TAB))
            panel->active_field = (panel->active_field - 1 + UI_FIELD_COUNT) % UI_FIELD_COUNT;

        int btn_y = py + ph - 100;

        if (strlen(panel->error_msg) > 0)
            DrawText(panel->error_msg, px + 14, btn_y - 26, 13, RED);

        int half = (pw - 36) / 2;
        bool confirm = draw_button("Apply",  px + 14,        btn_y, half, 38,
                                   (Color){0, 120, 60, 255});
        bool cancel  = draw_button("Cancel", px + 22 + half, btn_y, half, 38,
                                   (Color){100, 50,  0, 255});

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))  confirm = true;

        if (confirm) {
            if (try_apply_edit(panel)) {
                panel->edit_mode    = false;
                panel->error_msg[0] = '\0';
                generic_stack_pop(states, &trash);
            }
        }
        if (cancel) {
            panel->edit_mode    = false;
            panel->error_msg[0] = '\0';
            generic_stack_pop(states, &trash);
        }
    }

    return false;
}