#include "../includes/dlf.h"

void LoadSettings(Settings *settings) {
    FILE *file = fopen(CONFIG_PATH, "rb");
    if (!file) {
        settings->resolution_id = 0;
        settings->is_fullscreen = false;
        settings->volume = 1;
        settings->left_touch = KEY_LEFT;
        settings->right_touch = KEY_RIGHT;

        SaveSettings(settings);
        return;
    }

    fread(&settings->resolution_id, sizeof(int), 1, file);
    fread(&settings->is_fullscreen, sizeof(bool), 1, file);
    fread(&settings->volume, sizeof(float), 1, file);
    fread(&settings->left_touch, sizeof(int), 1, file);
    fread(&settings->right_touch, sizeof(int), 1, file);
    
    fclose(file);
}

void SaveSettings(Settings *settings) {
    FILE *file = fopen(CONFIG_PATH, "wb");
    if (!file)
        return;

    fwrite(&settings->resolution_id, sizeof(int), 1, file);
    fwrite(&settings->is_fullscreen, sizeof(bool), 1, file);
    fwrite(&settings->volume, sizeof(float), 1, file);
    fwrite(&settings->left_touch, sizeof(int), 1, file);
    fwrite(&settings->right_touch, sizeof(int), 1, file);

    fclose(file);
}