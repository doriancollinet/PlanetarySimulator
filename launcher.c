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
        "The Sun + planets + 102 asteroids + 15 comets —  118 bodies",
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
 

/* ======================================================================
   FILE LOAD
   ====================================================================== */
 
// Clears the bodies list and frees the trails of each body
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
 
// Loads bodies from a file. Returns NULL on success, or an error message on failure (pointer to a static buffer, so no need to free)
const char* load_bodies_from_file(const char* path, generic_list_t* bodies, simulation_config_t* config) {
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
    int n = 0;
    int line_num = 0;
 
    // Read configuration lines and then the number n
    bool found_n = false;
    while (fgets(line, sizeof(line), f)) {
        line_num++;
        line[strcspn(line, "\r\n")] = '\0';

        char* ptr = line; //line[0]
        while (*ptr == ' ' || *ptr == '\t') ptr++; // Skip spaces at the front of each line
        if (*ptr == '\0') continue; // empty line

        // Check for configuration lines (starting with #)
        if (*ptr == '#') {
            char key[64], value_str[64];
            if (sscanf(ptr, "# %63[^=]=%63s", key, value_str) == 2) { // flexible format : handles "# KEY=VALUE" and "#KEY=VALUE"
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
            snprintf(err, sizeof(err), "Line %d : invalid number of bodies (must be > 0).", line_num);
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
        int parsed = sscanf(line, " %63[^,],%f,%f,%f,%f,%f,%f,%d,%d,%d",name, &mass, &x, &y, &vx, &vy, &radius, &r, &g, &b);
 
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

// Saves the current bodies and configuration to a file. Returns NULL on success, or an error message on failure (pointer to a static buffer, so no need to free)
const char* save_bodies_to_file(const char* filename, generic_list_t* bodies, simulation_config_t* config) {
    if (strlen(filename) == 0) return "Error: filename is empty.";
    char path[74];
    snprintf(path, sizeof(path), "configs/%s.csv", filename);
    FILE* f = fopen(path, "w");
    if (!f) return "Error: could not create file.";

    fprintf(f, "# PHYSICS_STEP=%f\n", config->physics_step);
    fprintf(f, "# TRAIL_STEP=%f\n", config->trail_step);
    fprintf(f, "# INITIAL_MULTIPLIER=%f\n", config->multiplier);
    fprintf(f, "# INITIAL_TRAIL_LENGTH=%d\n", config->trail_length);
    fprintf(f, "# INITIAL_ZOOM=%e\n", config->zoom);
    fprintf(f, "# MAX_PHYSICS_STEP_FACTOR=%f\n", config->max_physics_step_factor);

    int n = generic_list_size(bodies);
    fprintf(f, "%d\n", n);

    double cm_x = 0, cm_y = 0, cv_x = 0, cv_y = 0;
    double total_m;
    for (generic_list_elmt_t* e = generic_list_head(bodies); e != NULL; e = generic_list_next(e)) {
        body_t* b = (body_t*)generic_list_data(e);
        total_m += b->mass;
        cm_x += (double)b->mass * b->pos.x;
        cm_y += (double)b->mass * b->pos.y;
        cv_x += (double)b->mass * b->vel.x;
        cv_y += (double)b->mass * b->vel.y;
    }
    if (total_m > 0) { cm_x /= total_m; cm_y /= total_m; cv_x /= total_m; cv_y /= total_m; }

    for (generic_list_elmt_t* e = generic_list_head(bodies); e != NULL; e = generic_list_next(e)) {
        body_t* b = (body_t*)generic_list_data(e);
        fprintf(f, "%s,%g,%e,%e,%e,%e,%g,%d,%d,%d\n",
                b->name, b->mass, b->pos.x - (float)cm_x, b->pos.y - (float)cm_y,
                b->vel.x - (float)cv_x, b->vel.y - (float)cv_y,
                b->radius, b->color.r, b->color.g, b->color.b);
    }
    fclose(f);
    return NULL;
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
 
// Initializes the launcher state
void ui_launcher_init(ui_launcher_t* l)
{
    l->last_path[0]       = '\0';
    l->path_field_active  = true;
    l->error_msg[0]       = '\0';
    l->files_loaded       = false;
    l->files.count        = 0;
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
 
// Clears the bodies list and frees the trails of each body
bool ui_launcher_update_and_draw(ui_launcher_t* l, generic_list_t* bodies, generic_stack_t* states, simulation_config_t* current_config)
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
    DrawText(title, (sw - tw) / 2, sh / 7, title_size, (Color){pulse, (unsigned char)(pulse / 3), 0, 255});
 
    const char* sub = "by Dorian & Severin"; //subtitle
    int stw = MeasureText(sub, 20);
    DrawText(sub, (sw - stw) / 2, sh / 7 + title_size + 12, 20, GRAY);
 
    // Line under the title
    DrawLine(sw / 4, sh / 7 + title_size + 44, 3 * sw / 4, sh / 7 + title_size + 44,(Color){60, 60, 60, 255});
 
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
        
        // Reset & Save current
        if (l->last_path[0] != '\0' || generic_list_size(bodies) > 0) {
            int bw2 = (l->last_path[0] != '\0') ? (bw - 110) : bw;
            if (l->last_path[0] != '\0' && (IsKeyPressed(KEY_R) || launcher_button("Reset simulation", bx, current_by, bw2, bh, (Color){100, 60, 0, 255}))) {
                launcher_clear_bodies(bodies);
                load_bodies_from_file(l->last_path, bodies, &l->loaded_config);
                generic_stack_pop(states, &trash);
                return true;
            }
            if (IsKeyPressed(KEY_S) || launcher_button("Save", bx + (l->last_path[0] != '\0' ? bw2 + 10 : 0), current_by, (l->last_path[0] != '\0' ? 100 : bw), bh, (Color){0, 80, 120, 255})) {
                generic_stack_push(states, (void*)APP_LAUNCHER_SAVE);
                l->error_msg[0] = '\0';
                l->save_name[0] = '\0';
            }
            current_by += sp;
        }

        if (IsKeyPressed(KEY_P) || launcher_button("Presets", bx, current_by, bw, bh, (Color){0, 70, 150, 255})) {
            generic_stack_push(states, (void*)APP_LAUNCHER_PRESETS);
            l->error_msg[0] = '\0';
        }
        current_by += sp;

        if (IsKeyPressed(KEY_L) || launcher_button("Load a file", bx, current_by, bw, bh, (Color){0, 110, 55, 255})) {
            generic_stack_push(states, (void*)APP_LAUNCHER_FILE);
            l->error_msg[0] = '\0';
            l->files_loaded = false; // Force reload when entering
        }
        current_by += sp;

        if (IsKeyPressed(KEY_E) || launcher_button("Empty simulator", bx, current_by, bw, bh, (Color){50, 50, 55, 255})) {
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
 
        // Error message & return button
        if (l->error_msg[0] != '\0') DrawText(l->error_msg, card_x, cy + 8, 16, RED);
        if (launcher_button("< Return", 60, sh - 90, 160, 50, (Color){55, 55, 55, 255})) generic_stack_pop(states, &trash);
 
        return false;
    }

    /* ----------------------------------------------------------------
       LOAD A FILE
       ---------------------------------------------------------------- */
    if (state == APP_LAUNCHER_FILE) {
        DrawText("Load a file", 60, sh / 5, 28, SKYBLUE);
        DrawLine(60, sh / 5 + 36, sw - 60, sh / 5 + 36, (Color){50, 50, 50, 255});
 
        // Pseudo-explorer logic
        if (!l->files_loaded) {
            if (l->files.count > 0) UnloadDirectoryFiles(l->files);
            char configDir[512];
            snprintf(configDir, sizeof(configDir), "%sconfigs", GetApplicationDirectory());
            l->files = LoadDirectoryFiles(configDir);
            l->files_loaded = true;
            l->selected_idx = 0;
        }

        // Keyboard navigation
        if (l->files.count > 0) {
            if (IsKeyPressed(KEY_DOWN) || (!IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_TAB))) {
                int start = l->selected_idx;
                do { l->selected_idx = (l->selected_idx + 1) % l->files.count; } 
                while (!IsFileExtension(l->files.paths[l->selected_idx], ".csv") && l->selected_idx != start);
            }
            if (IsKeyPressed(KEY_UP) || (IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_TAB))) {
                int start = l->selected_idx;
                do { l->selected_idx = (l->selected_idx - 1 + l->files.count) % l->files.count; }
                while (!IsFileExtension(l->files.paths[l->selected_idx], ".csv") && l->selected_idx != start);
            }
        }

        // Drawing list
        int list_y = sh / 5 + 60;
        int item_h = 35;
        int visible_count = 0;
        Vector2 mouse = GetMousePosition();

        for (int i = 0; i < (int)l->files.count; i++) {
            if (!IsFileExtension(l->files.paths[i], ".csv")) continue;
            
            Rectangle r = { 60, (float)(list_y + visible_count * item_h), (float)(sw - 120), (float)item_h };
            bool hov = CheckCollisionPointRec(mouse, r);
            if (hov && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) l->selected_idx = i;

            if (l->selected_idx == i) DrawRectangleRec(r, (Color){40, 80, 160, 200});
            else if (hov) DrawRectangleRec(r, (Color){30, 30, 50, 100});

            DrawText(GetFileName(l->files.paths[i]), (int)r.x + 10, (int)r.y + 7, 20, (l->selected_idx == i) ? WHITE : LIGHTGRAY);
            visible_count++;
        }

        if (visible_count == 0) DrawText("No .csv files found in configs/", 80, list_y, 20, RED);
 
        // Load button
        bool load = launcher_button("Load Selected", 60, sh - 90, 180, 50, (Color){0, 110, 55, 255});
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) load = true;
 
        if (load && visible_count > 0) {
            launcher_clear_bodies(bodies);
            const char* err = load_bodies_from_file(l->files.paths[l->selected_idx], bodies, &l->loaded_config);
            if (err) {
                snprintf(l->error_msg, sizeof(l->error_msg), "%s", err);
                launcher_clear_bodies(bodies); // cleans if partial load
            } else {
                strncpy(l->last_path, l->files.paths[l->selected_idx], LAUNCHER_PATH_LEN);
                l->error_msg[0] = '\0';
                generic_stack_pop(states, &trash); // pop FILE
                generic_stack_pop(states, &trash); // pop MAIN
                return true;
            }
        }
 
        // Error message
        if (l->error_msg[0] != '\0') DrawText(l->error_msg, 60, sh - 130, 16, RED);
        if (launcher_button("< Return", 260, sh - 90, 160, 50, (Color){55, 55, 55, 255})) generic_stack_pop(states, &trash);
        return false;
    }
 
    /* ----------------------------------------------------------------
       SAVE CURRENT STATE
       ---------------------------------------------------------------- */
    if (state == APP_LAUNCHER_SAVE) {
        DrawText("Save the current state of simulation", 60, sh / 5, 28, SKYBLUE);
        DrawLine(60, sh / 5 + 36, sw - 60, sh / 5 + 36, (Color){50, 50, 50, 255});

        int bw = 500, bh = 50;
        int bx = (sw - bw) / 2;
        int by = sh / 2 - 40;

        DrawText("Enter filename (saved as configs/filename.csv)", bx, by - 30, 20, LIGHTGRAY);
        Rectangle rect = { (float)bx, (float)by, (float)bw, (float)bh };
        DrawRectangleRec(rect, (Color){30, 30, 50, 255});
        DrawRectangleLinesEx(rect, 2.0f, SKYBLUE);
        
        char display[70];
        snprintf(display, sizeof(display), "%s%s", l->save_name, (int)(GetTime()*2)%2==0 ? "|" : "");
        DrawText(display, bx + 12, by + bh/2 - 11, 22, WHITE);

        int c = GetCharPressed();
        while (c > 0) {
            int len = (int)strlen(l->save_name);
            if (len < 60 && ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '-')) {
                l->save_name[len] = (char)c;
                l->save_name[len+1] = '\0';
            }
            c = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            int len = (int)strlen(l->save_name);
            if (len > 0) l->save_name[len-1] = '\0';
        }

        if (l->error_msg[0] != '\0') DrawText(l->error_msg, bx, by + bh + 15, 18, RED);

        if (launcher_button("Confirm Save", bx, by + bh + 50, 240, 50, (Color){0, 110, 55, 255}) || IsKeyPressed(KEY_ENTER)) {
            const char* err = save_bodies_to_file(l->save_name, bodies, current_config);
            if (err) strncpy(l->error_msg, err, 255);
            else {
                snprintf(l->last_path, LAUNCHER_PATH_LEN, "configs/%s.csv", l->save_name);
                l->loaded_config = *current_config;
                generic_stack_pop(states, &trash);
            }
        }
        
        if (launcher_button("Cancel", bx + 260, by + bh + 50, 240, 50, (Color){55, 55, 55, 255})) {
            generic_stack_pop(states, &trash);
        }

        return false;
    }

    return false;
}