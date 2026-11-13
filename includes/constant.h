#ifndef CONSTANT_H
#define CONSTANT_H

#define GAME_TITLE "DAGO LIFE"

#define CONFIG_PATH         "assets/data/settings.cfg"
#define DATA_PATH           "assets/data/save.dlf"
#define SETTINGS_FONT_PATH  "assets/fonts/Hack-Bold.ttf"

#define AUDIO_TEXT_WARNING "AUDIO: Device initialization failed. Running without audio."

// --- Monde (indépendant de la résolution : c'est la caméra qui projette) ---
#define MAP_WIDTH   10000
#define MAP_HEIGHT  1080

#define DEAD_ZONE_X 600
#define DEAD_ZONE_Y 150

#define INTRO_MAX_SCALE    0.5
#define GAME_READY_TEXT    "Tsindrio ny <ENTREE> raha hanomboka"

#define TIME_FORMAT 24.0f
#define TIME_SPEED  60.0f


#define FOG_CLOUDS_COUNT    6
#define MAX_SMOKE_PARTICLES 200
#define MAX_RAIN_DROPS      350

#define DEFAULT_LIFE  100
#define DEFAULT_MONEY 1500

#endif