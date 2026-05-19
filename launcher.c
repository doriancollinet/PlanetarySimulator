#include "launcher.h"

/* ======================================================================
   BASIC CONFIGURATIONS
   ====================================================================== */

typedef struct {
    const char* name;        // name
    const char* description; // short description
    const char* file;        // relative path from the executable folder
} preset_info_t;

static const preset_info_t PRESETS[] = {
    {
        "Solar System",
        "The Sun + 8 planets + the Moon — 10 bodies",
        "configs/solar_system.csv"
    },
    {
        "Binary stars",
        "2 stars in mutual orbit + 2 planets  —  4 bodies",
        "configs/binary_star.csv"
    },
    {
        "TRAPPIST-1",
        "7 compact exoplanets around a red dwarf  —  8 bodies",
        "configs/trappist1.csv"
    },
    {
        "Asteroids belt",
        "The Sun + planets + 102 asteroids + 15 comets —  120 bodies",
        "configs/asteroid_belt.csv"
    },
};
static const int PRESET_COUNT = 4;

/* ======================================================================
   INTERNAL HELPERS
   ====================================================================== */
 
// Generic buttons : returns true if clicked
static bool launcher_button(const char* label, int x, int y, int w, int h, Color col)
{
    Rectangle rect = { (float)x, (float)y, (float)w, (float)h };
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    Color bg = hovered
        ? (Color){ (unsigned char)fminf(col.r + 45, 255),
                   (unsigned char)fminf(col.g + 45, 255),
                   (unsigned char)fminf(col.b + 45, 255), 255 }
        : col;
    DrawRectangleRec(rect, bg);
    DrawRectangleLinesEx(rect, 2.0f, hovered ? WHITE : (Color){180,180,180,255});
    int tw = MeasureText(label, 22);
    DrawText(label, x + (w - tw) / 2, y + h / 2 - 11, 22, WHITE);
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
 
// Input file
static void launcher_text_field(char* buf, int maxlen, int x, int y, int w, int h, bool active)
{
    Rectangle rect = { (float)x, (float)y, (float)w, (float)h };
    Color bg     = active ? (Color){40, 40, 80, 255} : (Color){30, 30, 30, 255};
    Color border = active ? SKYBLUE : GRAY;
    DrawRectangleRec(rect, bg);
    DrawRectangleLinesEx(rect, 2.0f, border);
 
    // Blinking cursor
    char display[LAUNCHER_PATH_LEN + 2];
    if (active && ((int)(GetTime() * 2) % 2 == 0))
        snprintf(display, sizeof(display), "%s|", buf);
    else
        snprintf(display, sizeof(display), "%s", buf);
 
    // Display of the text
    DrawText(display, x + 8, y + h / 2 - 10, 18, WHITE);
 
    if (active) {
        int c;
        while ((c = GetCharPressed()) != 0) {
            int len = (int)strlen(buf);
            if (len < maxlen - 1 && c >= 32 && c <= 126) {
                buf[len]     = (char)c;
                buf[len + 1] = '\0';
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            int len = (int)strlen(buf);
            if (len > 0) buf[len - 1] = '\0';
        }
    }
}

/* ======================================================================
   FILE LOAD
   ====================================================================== */
 
void launcher_clear_bodies(generic_list_t* bodies)
{
    // Free the trails of each body
    for (generic_list_elmt_t* e = generic_list_head(bodies); e != NULL; e = generic_list_next(e)) {
        body_t* b = (body_t*)generic_list_data(e);
        ds_trail_destroy(b);
        free(b->name);
        free(b);
    }
    generic_list_destroy(bodies);
    generic_list_init(bodies, NULL, NULL, NULL);
}
 
const char* load_bodies_from_file(const char* path, generic_list_t* bodies, simulation_config_t* config)
{
    // Static buffer for the error message
    static char err[256];

    // Default configuration values
    config->physics_step = 8640.0f;
    config->trail_step = 86400.0f;
    config->multiplier = 100.0f;
    config->trail_length = 145;
    config->zoom = 1e-9f;
    config->max_physics_step_factor = 10.0f;
 
    FILE* f = fopen(path, "r");
    if (!f) {
        snprintf(err, sizeof(err), "File not found :\n  %s", path);
        return err;
    }
 
    char line[512];
    int  n        = 0;
    int  line_num = 0;
 
    // Read configuration lines and then the number n
    bool found_n = false;
    while (fgets(line, sizeof(line), f)) {
        line_num++;
        // Remove spaces at the beginning of a line
        line[strcspn(line, "\r\n")] = '\0';

        // Skip spaces at the front of each line
        char* ptr = line;
        while (*ptr == ' ' || *ptr == '\t') ptr++;

        if (*ptr == '\0') continue; // empty line

        // Check for configuration lines (starting with #)
        if (*ptr == '#') {
            char key[64], value_str[64];
            // flexible format : "# KEY=VALUE" ou "#KEY=VALUE"
            if (sscanf(ptr, "# %63[^=]=%63s", key, value_str) == 2 || 
                sscanf(ptr, "#%63[^=]=%63s", key, value_str) == 2) {
                if (strcmp(key, "PHYSICS_STEP") == 0)           config->physics_step = atof(value_str);
                else if (strcmp(key, "TRAIL_STEP") == 0)       config->trail_step = atof(value_str);
                else if (strcmp(key, "INITIAL_MULTIPLIER") == 0) config->multiplier = atof(value_str);
                else if (strcmp(key, "INITIAL_TRAIL_LENGTH") == 0) config->trail_length = atoi(value_str);
                else if (strcmp(key, "INITIAL_ZOOM") == 0)     config->zoom = atof(value_str);
                else if (strcmp(key, "MAX_PHYSICS_STEP_FACTOR") == 0) config->max_physics_step_factor = atof(value_str);
            }
            continue; // Process next line
        }

        if (sscanf(line, "%d", &n) != 1 || n <= 0) {
            fclose(f);
            snprintf(err, sizeof(err),
                     "Line %d : invalid number of bodies (must be > 0).", line_num);
            return err;
        }
        found_n = true;
        break;
    }
 
    if (!found_n) {
        fclose(f);
        snprintf(err, sizeof(err), "Empty file");
        return err;
    }
 
    // Read the n bodies
    int loaded = 0;
    while (fgets(line, sizeof(line), f) && loaded < n) {
        line_num++;
        // Delete \r\n at the end of the line
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '#' || line[0] == '\0') continue;
 
        char  name[64];
        float mass, x, y, vx, vy, radius;
        int   r, g, b;
 
        // Format : name,mass,x,y,vx,vy,radius,R,G,B
        // %63[^,] reads until the coma (spaces are allowed in the name)
        int parsed = sscanf(line, " %63[^,],%f,%f,%f,%f,%f,%f,%d,%d,%d",
                            name, &mass, &x, &y, &vx, &vy, &radius, &r, &g, &b);
 
        if (parsed != 10) {
            fclose(f);
            snprintf(err, sizeof(err),
                     "Line %d : invalid format (%d read fields on the 10 awaited).\n"
                     "  Awaited : name,mass,x,y,vx,vy,radius,R,G,B",
                     line_num, parsed);
            return err;
        }
        if (mass <= 0.0f) {
            fclose(f);
            snprintf(err, sizeof(err), "Line %d : the mass must be > 0.", line_num);
            return err;
        }
        if (radius <= 0.0f) {
            fclose(f);
            snprintf(err, sizeof(err), "Line %d : the radius must be > 0.", line_num);
            return err;
        }
 
        r = r < 0 ? 0 : (r > 255 ? 255 : r);
        g = g < 0 ? 0 : (g > 255 ? 255 : g);
        b = b < 0 ? 0 : (b > 255 ? 255 : b);
 
        // Creation of the body
        body_t* body      = (body_t*)malloc(sizeof(body_t));
        char*   name_copy = (char*)malloc(strlen(name) + 1);
        if (!body || !name_copy) {
            free(body);
            free(name_copy);
            fclose(f);
            snprintf(err, sizeof(err), "Line %d : memory error.", line_num);
            return err;
        }
        strcpy(name_copy, name);
 
        Color color = { (unsigned char)r, (unsigned char)g, (unsigned char)b, 255 };
        ds_body_init_from_raw(body, name_copy, mass, x, y, vx, vy, radius, color);
        ds_bodies_list_append(bodies, body);
        loaded++;
    }
 
    fclose(f);
 
    // Final check
    if (loaded < n) {
        snprintf(err, sizeof(err),
                 "Error : %d bodies loaded on %d awaited.\n"
                 "Check that the file contains the right amount of bodies.",
                 loaded, n);
        return err;
    }
 
    return NULL; // success
}
 
// Loads a preset thanks to its index
static const char* try_load_preset(int idx, generic_list_t* bodies, simulation_config_t* config)
{
    if (idx < 0 || idx >= PRESET_COUNT) return "Invalid index of preset.";

    const char* appDir = GetApplicationDirectory();   // returns the executable file (with the final slash)
    char fullPath[640];
    snprintf(fullPath, sizeof(fullPath), "%s%s", appDir, PRESETS[idx].file);
 
    return load_bodies_from_file(fullPath, bodies, config);
}

/* ======================================================================
   INITIALIZATION
   ====================================================================== */
 
void ui_launcher_init(ui_launcher_t* l)
{
    l->file_path[0]       = '\0';
    l->last_path[0]       = '\0';
    l->path_field_active  = true;
    l->error_msg[0]       = '\0';
    l->loaded_config = (simulation_config_t){
        .physics_step = 8640.0f,
        .trail_step = 86400.0f,
        .multiplier = 100.0f,
        .trail_length = 145,
        .zoom = 1e-9f,
        .max_physics_step_factor = 10.0f
    };
}
 
/* ======================================================================
   LAUNCHER
   ====================================================================== */
 
bool ui_launcher_update_and_draw(ui_launcher_t* l, generic_list_t* bodies, generic_stack_t* states)
{
    AppState state = (AppState)generic_stack_peek(states);
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    float t = (float)GetTime();
 
    // Background
    DrawRectangleGradientV(0, 0, sw, sh,
        (Color){4, 6, 22, 255},
        (Color){12, 4, 30, 255});
 
    // Some decorative stars
    for (int i = 0; i < 80; i++) {
        int sx = (int)((i * 137 + 53) % sw);
        int sy = (int)((i * 251 + 17) % sh);
        unsigned char brightness = 80 + (unsigned char)((i * 73) % 130);
        DrawPixel(sx, sy, (Color){brightness, brightness, brightness, 255});
    }
 
    // Title
    const char* title = "PLANETARY SIMULATOR";
    int title_size    = 52;
    int tw            = MeasureText(title, title_size);
    unsigned char pulse = (unsigned char)(195 + 55 * sinf(t * 1.6f));
    DrawText(title, (sw - tw) / 2, sh / 7, title_size,
             (Color){pulse, (unsigned char)(pulse / 3), 0, 255});
 
    const char* sub = "by Dorian & Severin";
    int stw = MeasureText(sub, 20);
    DrawText(sub, (sw - stw) / 2, sh / 7 + title_size + 12, 20, GRAY);
 
    // Line under the title
    DrawLine(sw / 4, sh / 7 + title_size + 44, 3 * sw / 4, sh / 7 + title_size + 44,
             (Color){60, 60, 60, 255});
 
    void* trash; // For generic_stack_pop

    /* ----------------------------------------------------------------
       MAIN MENU
       ---------------------------------------------------------------- */
    if (state == APP_LAUNCHER_MAIN) {
        int bw = 440, bh = 62;
        int bx = (sw - bw) / 2;
        int by = sh / 2 - 20;
        int sp = 82; // vertical spacing between buttons
 
        int current_by = by;

        // Reset to last loaded file
        if (l->last_path[0] != '\0') {
            if (launcher_button("Reset to last loaded", bx, current_by, bw, bh, (Color){100, 60, 0, 255})) {
                launcher_clear_bodies(bodies);
                load_bodies_from_file(l->last_path, bodies, &l->loaded_config);
                generic_stack_pop(states, &trash);
                return true;
            }
            current_by += sp;
        }

        if (launcher_button("Presets", bx, current_by, bw, bh, (Color){0, 70, 150, 255})) {
            generic_stack_push(states, (void*)APP_LAUNCHER_PRESETS);
            l->error_msg[0] = '\0';
        }
        current_by += sp;

        if (launcher_button("Load a file", bx, current_by, bw, bh, (Color){0, 110, 55, 255})) {
            generic_stack_push(states, (void*)APP_LAUNCHER_FILE);
            l->error_msg[0] = '\0';
        }
        current_by += sp;

        if (launcher_button("Empty simulator", bx, current_by, bw, bh, (Color){50, 50, 55, 255})) {
            launcher_clear_bodies(bodies);
            generic_stack_pop(states, &trash);
            return true;
        }
        current_by += sp;

        if (launcher_button("Exit simulation", bx, current_by, bw, bh, 
                            (Color){150, 0, 0, 255})) {
            launcher_clear_bodies(bodies);
            generic_stack_pop(states, &trash); // pop APP_LAUNCHER_MAIN
            generic_stack_pop(states, &trash); // pop APP_SIMULATION
            return true;
        }
 
        // Keyboard control : ESC -> quit
        DrawText("ESC : resume", (sw - MeasureText("ESC : resume", 18)) / 2,
                 sh - 36, 18, DARKGRAY);
        return false;
    }

/* ----------------------------------------------------------------
       LIST OF PRESETS
       ---------------------------------------------------------------- */
    if (state == APP_LAUNCHER_PRESETS) {
        DrawText("Choose a preset",
                 60, sh / 5, 28, SKYBLUE);
        DrawLine(60, sh / 5 + 36, sw - 60, sh / 5 + 36, (Color){50, 50, 50, 255});
 
        int card_x  = 80;
        int card_w  = sw - 160;
        int card_h  = 72;
        int cy      = sh / 5 + 52;
        int spacing = 88;
 
        for (int i = 0; i < PRESET_COUNT; i++) {
            Rectangle card = { (float)card_x, (float)cy, (float)card_w, (float)card_h };
            bool hov = CheckCollisionPointRec(GetMousePosition(), card);
            DrawRectangleRec(card, hov ? (Color){30, 55, 100, 255} : (Color){18, 28, 55, 255});
            DrawRectangleLinesEx(card, 2.0f, hov ? SKYBLUE : (Color){50, 50, 80, 255});
 
            DrawText(PRESETS[i].name, card_x + 18, cy + 9,  24, WHITE);
            DrawText(PRESETS[i].description, card_x + 18, cy + 40, 16, LIGHTGRAY);
 
            // Decorative arrow to the right
            DrawText(">", card_x + card_w - 30, cy + card_h / 2 - 10, 22,
                     hov ? SKYBLUE : GRAY);
 
            if (hov && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                launcher_clear_bodies(bodies); // Clear existing bodies before loading new ones
                const char* err = try_load_preset(i, bodies, &l->loaded_config);
                if (err) {
                    snprintf(l->error_msg, sizeof(l->error_msg), "%s", err);
                } else {
                    strncpy(l->last_path, PRESETS[i].file, LAUNCHER_PATH_LEN);
                    l->error_msg[0] = '\0';
                    // On vide la pile du launcher avant de lancer la simu
                    generic_stack_pop(states, &trash); // pop PRESETS
                    generic_stack_pop(states, &trash); // pop MAIN
                    return true;
                }
            }
            cy += spacing;
        }
 
        // Error message
        if (l->error_msg[0] != '\0') {
            DrawText(l->error_msg, card_x, cy + 8, 16, RED);
        }
 
        if (launcher_button("< Return", 60, sh - 90, 160, 50, (Color){55, 55, 55, 255}))
            generic_stack_pop(states, &trash);
 
        return false;
    }

    /* ----------------------------------------------------------------
       LOAD A FILE
       ---------------------------------------------------------------- */
    if (state == APP_LAUNCHER_FILE) {
        DrawText("Load a file",
                 60, sh / 5, 28, SKYBLUE);
        DrawLine(60, sh / 5 + 36, sw - 60, sh / 5 + 36, (Color){50, 50, 50, 255});
 
        // Input field of the path to the file
        int fy = sh / 2 - 50;
        DrawText("Path to the file (.csv) :", 60, fy - 28, 19, LIGHTGRAY);
 
        Rectangle field_rect = { 60.0f, (float)fy, (float)(sw - 120), 44.0f };
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            l->path_field_active = CheckCollisionPointRec(GetMousePosition(), field_rect);
 
        launcher_text_field(l->file_path, LAUNCHER_PATH_LEN,
                            60, fy, sw - 120, 44,
                            l->path_field_active);
 
        // Reminder of the awaited format of the file
        int fx = 60, info_y = fy + 56;
        DrawText("Awaited format :", fx, info_y, 17, GRAY);
        DrawText("  Line 1 (or after comments #) : N   (number of bodies > 0)",
                 fx, info_y + 22, 15, (Color){140,140,140,255});
        DrawText("  Following lines : name,mass,x,y,vx,vy,radius,R,G,B",
                 fx, info_y + 42, 15, (Color){140,140,140,255});
        DrawText("  mass > 0, radius > 0   |   R, G, B : entire numbers 0-255",
                 fx, info_y + 62, 15, (Color){140,140,140,255});
        DrawText("  Example : Earth,5.972e24,1.496e11,0,0,29780,6.378e6,65,105,225",
                 fx, info_y + 82, 15, (Color){100,180,100,255});
 
        // Load button
        bool load = launcher_button("Load", 60, sh - 90, 180, 50,
                                    (Color){0, 110, 55, 255});
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) load = true;
 
        if (load) {
            if (strlen(l->file_path) == 0) {
                snprintf(l->error_msg, sizeof(l->error_msg),
                         "Please enter the path to a file.");
            } else {
                launcher_clear_bodies(bodies);
                const char* err = load_bodies_from_file(l->file_path, bodies, &l->loaded_config); // Pass config struct
                if (err) {
                    snprintf(l->error_msg, sizeof(l->error_msg), "%s", err);
                    launcher_clear_bodies(bodies); // cleans if partial load
                } else {
                    strncpy(l->last_path, l->file_path, LAUNCHER_PATH_LEN);
                    l->error_msg[0] = '\0';
                    // On vide la pile du launcher avant de lancer la simu
                    generic_stack_pop(states, &trash); // pop FILE
                    generic_stack_pop(states, &trash); // pop MAIN
                    return true;
                }
            }
        }
 
        // Error message
        if (l->error_msg[0] != '\0') {
            DrawText(l->error_msg, 60, sh - 130, 16, RED);
        }
 
        if (launcher_button("< Return", 260, sh - 90, 160, 50,
                            (Color){55, 55, 55, 255}))
            generic_stack_pop(states, &trash);
 
        return false;
    }
 
    return false;
}