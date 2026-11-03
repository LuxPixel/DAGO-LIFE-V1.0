#include "../../includes/dlf.h"

void LoadSettings(Settings *settings)
{
    int data_size = 0;
    unsigned char *data = LoadFileData(CONFIG_PATH, &data_size);

    const int expected_size =
        sizeof(int) +        // resolution_id
        sizeof(bool) +       // is_fullscreen
        sizeof(float) +      // volume
        sizeof(int) +        // left_touch
        sizeof(int);         // right_touch

    if (data == NULL || data_size < expected_size) {
        settings->resolution_id = 0;
        settings->is_fullscreen = true;
        settings->volume = 1.0f;
        settings->left_touch = KEY_LEFT;
        settings->right_touch = KEY_RIGHT;
        printf("WARNING: Loading Default settings\n");
        SaveSettings(settings);
        if (data) UnloadFileData(data);
        return;
    }

    int offset = 0;
    memcpy(&settings->resolution_id, data + offset, sizeof(int));   offset += sizeof(int);
    memcpy(&settings->is_fullscreen, data + offset, sizeof(bool));  offset += sizeof(bool);
    memcpy(&settings->volume,       data + offset, sizeof(float)); offset += sizeof(float);
    memcpy(&settings->left_touch,   data + offset, sizeof(int));   offset += sizeof(int);
    memcpy(&settings->right_touch,  data + offset, sizeof(int));   offset += sizeof(int);
    printf("Settings loaded successfully (size=%d)\n", data_size);
    UnloadFileData(data);
}

void SaveSettings(Settings *settings)
{
    unsigned char buffer[
        sizeof(int) + sizeof(bool) + sizeof(float) + sizeof(int) + sizeof(int)
    ];
    int offset = 0;
    memcpy(buffer + offset, &settings->resolution_id, sizeof(int));   offset += sizeof(int);
    memcpy(buffer + offset, &settings->is_fullscreen, sizeof(bool));  offset += sizeof(bool);
    memcpy(buffer + offset, &settings->volume,       sizeof(float)); offset += sizeof(float);
    memcpy(buffer + offset, &settings->left_touch,   sizeof(int));   offset += sizeof(int);
    memcpy(buffer + offset, &settings->right_touch,  sizeof(int));   offset += sizeof(int);

    bool success = SaveFileData(CONFIG_PATH, buffer, offset);
    printf(success ? "Settings saved successfully (%d bytes)\n"
                   : "WARNING: Settings not saved\n", offset);
}