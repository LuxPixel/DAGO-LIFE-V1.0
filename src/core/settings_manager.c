#include "../../includes/dlf.h"

void LoadSettings(Settings *settings)
{
    int data_size = 0;
    unsigned char *data = LoadFileData(CONFIG_PATH, &data_size);

    if (data == NULL || data_size < (int)(sizeof(int) * 2 + sizeof(float) + sizeof(int) * 7)) {
        // Fichier absent ou corrompu → défauts
        settings->resolution_id = 0;
        settings->is_fullscreen = true;
        settings->volume = 1;
        settings->left_touch = KEY_LEFT;
        settings->right_touch = KEY_RIGHT;
        printf("WARNING: Loading Default settings\n");
        SaveSettings(settings);
        if (data) UnloadFileData(data);
        return;
    }

    int offset = 0;
    memcpy(&settings->resolution_id, data + offset, sizeof(int)); offset += sizeof(int);
    memcpy(&settings->is_fullscreen, data + offset, sizeof(bool)); offset += sizeof(bool);
    memcpy(&settings->volume, data + offset, sizeof(float)); offset += sizeof(float);
    memcpy(&settings->left_touch, data + offset, sizeof(int)); offset += sizeof(int);
    memcpy(&settings->right_touch, data + offset, sizeof(int)); offset += sizeof(int);
    // if (fread(&settings->key_inventory, sizeof(int), 1, file) != 1) settings->key_inventory = KEY_I;
    // if (fread(&settings->key_minimap, sizeof(int), 1, file) != 1)   settings->key_minimap   = KEY_M;
    // if (fread(&settings->key_shop, sizeof(int), 1, file) != 1)      settings->key_shop      = KEY_E;
    // if (fread(&settings->key_mission, sizeof(int), 1, file) != 1)   settings->key_mission   = KEY_J;
    // if (fread(&settings->key_quit, sizeof(int), 1, file) != 1)      settings->key_quit      = KEY_Q;
    printf("Settings loaded successfully\n");
    UnloadFileData(data);   
}

void SaveSettings(Settings *settings)
{
    unsigned char buffer[sizeof(int) * 2 + sizeof(float) + sizeof(int) * 7];
    int offset = 0;
    memcpy(buffer + offset, &settings->resolution_id, sizeof(int)); offset += sizeof(int);
    memcpy(buffer + offset, &settings->is_fullscreen, sizeof(bool)); offset += sizeof(bool);
    memcpy(buffer + offset, &settings->volume, sizeof(float)); offset += sizeof(float);
    memcpy(buffer + offset, &settings->left_touch, sizeof(int)); offset += sizeof(int);
    memcpy(buffer + offset, &settings->right_touch, sizeof(int)); offset += sizeof(int);
    // SaveFileData retourne true en cas de succès (booléen standard)
    bool success = SaveFileData(CONFIG_PATH, buffer, offset);
    if (success) { printf("Settings saved successfully\n"); }
    else { printf("WARNING: Settings not saved\n"); }
}