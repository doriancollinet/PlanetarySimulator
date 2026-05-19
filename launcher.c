include "launcher.h"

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
        "The Sun + Mars + Jupiter + 14 asteroids  —  17 bodies",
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
 
    // Blinking curson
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
    }
    generic_list_destroy(bodies);
    generic_list_init(bodies, NULL, NULL, NULL);
}
 
const char* load_bodies_from_file(const char* path, generic_list_t* bodies)
{
    // Static buffer for the error message
    static char err[256];
 
    FILE* f = fopen(path, "r");
    if (!f) {
        snprintf(err, sizeof(err), "File not found :\n  %s", path);
        return err;
    }
 
    char line[512];
    int  n        = 0;
    int  line_num = 0;
 
    // Read n 
    bool found_n = false;
    while (fgets(line, sizeof(line), f)) {
        line_num++;
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;
 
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
        // Supprimer \r\n en fin de ligne
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '#' || line[0] == '\0') continue;
 
        char  name[64];
        float mass, x, y, vx, vy, radius;
        int   r, g, b;
 
        // Format : name,mass,x,y,vx,vy,radius,R,G,B
        // %63[^,] reads until the coma (manages spaces in the name)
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
static const char* try_load_preset(int idx, generic_list_t* bodies)
{
    if (idx < 0 || idx >= PRESET_COUNT) return "Invalid index of preset.";

    const char* appDir = GetApplicationDirectory();   // returns the executable file (with the final slash)
    char fullPath[640];
    snprintf(fullPath, sizeof(fullPath), "%s%s", appDir, PRESETS[idx].file);
 
    return load_bodies_from_file(fullPath, bodies);
}
