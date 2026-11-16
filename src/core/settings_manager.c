#include "../../includes/dlf.h"

void LoadSettings(Settings *settings)
{
    int data_size = 0;
    unsigned char *data = LoadFileData(CONFIG_PATH, &data_size);

    const int expected_size = sizeof(float) + sizeof(float);

    settings->volume_music        = 1.0f;
    settings->volume_sfx        = 1.0f;

    if (data == NULL || data_size < expected_size) {
        printf("WARNING: Loading Default settings\n");
        SaveSettings(settings);
        if (data) UnloadFileData(data);
        return;
    }

    int offset = 0;
    memcpy(&settings->volume_music, data + offset, sizeof(float)); offset += sizeof(float);
    memcpy(&settings->volume_sfx, data + offset, sizeof(float)); offset += sizeof(float);

    // Garde-fou
    if (settings->volume_music < 0.0f) settings->volume_music = 0.0f;
    if (settings->volume_music > 1.0f) settings->volume_music = 1.0f;

    if (settings->volume_sfx < 0.0f) settings->volume_sfx = 0.0f;
    if (settings->volume_sfx > 1.0f) settings->volume_sfx = 1.0f;

    printf("Settings loaded successfully (size=%d)\n", data_size);
    UnloadFileData(data);
}

void SaveSettings(Settings *settings)
{
    unsigned char buffer[sizeof(float) + sizeof(float)];
    int offset = 0;
    memcpy(buffer + offset, &settings->volume_music, sizeof(float)); offset += sizeof(float);
    memcpy(buffer + offset, &settings->volume_music, sizeof(float)); offset += sizeof(float);

    bool success = SaveFileData(CONFIG_PATH, buffer, offset);
    printf(success ? "Settings saved successfully (%d bytes)\n"
                   : "WARNING: Settings not saved\n", offset);
}