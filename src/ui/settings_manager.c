#include "../../includes/dlf.h"

void LoadSettings(t_settings *settings) {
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

    size_t ret;
    ret = fread(&settings->resolution_id, sizeof(int), 1, file);
    ret = fread(&settings->is_fullscreen, sizeof(bool), 1, file);
    ret = fread(&settings->volume, sizeof(float), 1, file);
    ret = fread(&settings->left_touch, sizeof(int), 1, file);
    ret = fread(&settings->right_touch, sizeof(int), 1, file);
    (void)ret;
    
    fclose(file);
}

void SaveSettings(t_settings *settings) {
    FILE *file = fopen(CONFIG_PATH, "wb");
    if (!file)
        return;

    size_t ret;
    ret = fwrite(&settings->resolution_id, sizeof(int), 1, file);
    ret = fwrite(&settings->is_fullscreen, sizeof(bool), 1, file);
    ret = fwrite(&settings->volume, sizeof(float), 1, file);
    ret = fwrite(&settings->left_touch, sizeof(int), 1, file);
    ret = fwrite(&settings->right_touch, sizeof(int), 1, file);
    (void)ret;

    fclose(file);
}