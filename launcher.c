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

