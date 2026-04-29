#include "../../includes/dlf.h"

void LoadSettings(Settings *settings) {
    FILE *file = fopen(CONFIG_PATH, "rb");
    if (!file) {
        settings->resolution_id = 0;
        settings->is_fullscreen = false;
        settings->volume = 1;
        settings->left_touch = KEY_LEFT;
        settings->right_touch = KEY_RIGHT;
        settings->key_inventory = KEY_I;
        settings->key_minimap = KEY_M;
        settings->key_shop = KEY_E;
        settings->key_mission = KEY_J;
        settings->key_quit = KEY_Q;

        SaveSettings(settings);
        return;
    }

    size_t ret;
    ret = fread(&settings->resolution_id, sizeof(int), 1, file);
    ret = fread(&settings->is_fullscreen, sizeof(bool), 1, file);
    ret = fread(&settings->volume, sizeof(float), 1, file);
    ret = fread(&settings->left_touch, sizeof(int), 1, file);
    ret = fread(&settings->right_touch, sizeof(int), 1, file);
    if (fread(&settings->key_inventory, sizeof(int), 1, file) != 1) settings->key_inventory = KEY_I;
    if (fread(&settings->key_minimap, sizeof(int), 1, file) != 1)   settings->key_minimap   = KEY_M;
    if (fread(&settings->key_shop, sizeof(int), 1, file) != 1)      settings->key_shop      = KEY_E;
    if (fread(&settings->key_mission, sizeof(int), 1, file) != 1)   settings->key_mission   = KEY_J;
    if (fread(&settings->key_quit, sizeof(int), 1, file) != 1)      settings->key_quit      = KEY_Q;
    
    (void)ret;
    
    fclose(file);
}

void SaveSettings(Settings *settings) {
    FILE *file = fopen(CONFIG_PATH, "wb");
    if (!file)
        return;

    size_t ret;
    ret = fwrite(&settings->resolution_id, sizeof(int), 1, file);
    ret = fwrite(&settings->is_fullscreen, sizeof(bool), 1, file);
    ret = fwrite(&settings->volume, sizeof(float), 1, file);
    ret = fwrite(&settings->left_touch, sizeof(int), 1, file);
    ret = fwrite(&settings->right_touch, sizeof(int), 1, file);
    ret = fwrite(&settings->key_inventory, sizeof(int), 1, file);
    ret = fwrite(&settings->key_minimap, sizeof(int), 1, file);
    ret = fwrite(&settings->key_shop, sizeof(int), 1, file);
    ret = fwrite(&settings->key_mission, sizeof(int), 1, file);
    ret = fwrite(&settings->key_quit, sizeof(int), 1, file);
    (void)ret;

    fclose(file);
}