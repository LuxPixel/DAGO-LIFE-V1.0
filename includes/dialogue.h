#ifndef DIALOGUE_H
#define DIALOGUE_H

#include "raylib.h"
#include <stdbool.h>

#define DIALOGUE_MAX_LINES    32
#define DIALOGUE_MAX_TEXT     256
#define DIALOGUE_BOX_HEIGHT   120
#define DIALOGUE_BOX_MARGIN   20
#define DIALOGUE_TEXT_SPEED   40.0f   // caractères par seconde

// Identifiants de locuteurs (extensible)
typedef enum {
    SPEAKER_NONE = 0,
    SPEAKER_PLAYER,
    SPEAKER_NPC,
    SPEAKER_NARRATOR,
    SPEAKER_SHOPKEEPER,
    SPEAKER_COUNT
} SpeakerId;

typedef struct {
    char       text[DIALOGUE_MAX_TEXT];
    SpeakerId  speaker;
    bool       is_input;   // true = ligne de saisie (futur)
} DialogueLine;

typedef struct {
    DialogueLine lines[DIALOGUE_MAX_LINES];
    int          total_lines;
    int          active_line;

    // État runtime
    bool         is_active;
    bool         is_done;
    float        char_timer;    // accumulation pour l'effet typewriter
    int          visible_chars; // nb de caractères affichés
} Dialogue;

// Cycle de vie
void InitDialogue(Dialogue *d);
void StartDialogue(Dialogue *d, const DialogueLine *lines, int count);
void AdvanceDialogue(Dialogue *d);
void UpdateDialogue(Dialogue *d, float dt);
void CloseDialogue(Dialogue *d);

// État
bool IsDialogueActive(const Dialogue *d);
bool IsDialogueDone(const Dialogue *d);
const DialogueLine *GetCurrentLine(const Dialogue *d);

// Affichage
void DrawDialogue(const Dialogue *d, int screen_w, int screen_h);
void DrawDialogueBox(const Dialogue *d, Rectangle box);
void DrawDialogueLine(const DialogueLine *line, Rectangle box, int visible_chars);
void DrawSpeakerName(SpeakerId speaker, Rectangle box);

// Helper
const char *SpeakerName(SpeakerId speaker);
Color       SpeakerColor(SpeakerId speaker);

#endif // DIALOGUE_H