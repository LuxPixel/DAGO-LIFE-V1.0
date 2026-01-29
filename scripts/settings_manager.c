#include "../includes/dlf.h"

void LoadSettings(Settings *settings) {
    FILE *f = fopen(CONFIG_PATH, "r");
    if (!f) return;
    if (fscanf(f, "volume=%f\nresolution_id=%d\nleft_touch=%d\nright_touch=%d\n",
            &settings->volume, &settings->resolution_id, &settings->left_touch, &settings->right_touch) != 4) {
        fprintf(stderr, "Warning: Could not read all settings\n");
    }
    fclose(f);
}

void SaveSettings(Settings *settings) {
    FILE *f = fopen(CONFIG_PATH, "w");
    if (!f) return;
    if (fprintf(f, "volume=%.3f\nresolution_id=%d\nleft_touch=%d\nright_touch=%d\n",
            settings->volume, settings->resolution_id, settings->left_touch, settings->right_touch)) {
        fprintf(stderr, "Warning: Could not save all settings\n");
    };
    fclose(f);
}