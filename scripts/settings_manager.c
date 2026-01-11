#include "../includes/dlf.h"

void LoadSettings(Settings *settings) {
    FILE *f = fopen(CONFIG_PATH, "r");
    if (!f) return;
    fscanf(f, "volume=%f\nresolution_id=%d\nleft_touch=%d\nright_touch=%d\n",
           &settings->volume, &settings->resolution_id, &settings->left_touch, &settings->right_touch);
    fclose(f);
}

void SaveSettings(Settings *settings) {
    FILE *f = fopen(CONFIG_PATH, "w");
    if (!f) return;
    fprintf(f, "volume=%.3f\nresolution_id=%d\nleft_touch=%d\nright_touch=%d\n",
            settings->volume, settings->resolution_id, settings->left_touch, settings->right_touch);
    fclose(f);
}