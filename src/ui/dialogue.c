#include "../../includes/dialogue.h"
#include <string.h>

// ------------------------------------------------------------------
// Cycle de vie
// ------------------------------------------------------------------
void InitDialogue(Dialogue *d)
{
    memset(d, 0, sizeof(Dialogue));
    d->is_active = false;
    d->is_done   = true;
}

void StartDialogue(Dialogue *d, const DialogueLine *lines, int count)
{
    if (!d || !lines || count <= 0) return;
    if (count > DIALOGUE_MAX_LINES) count = DIALOGUE_MAX_LINES;

    memcpy(d->lines, lines, sizeof(DialogueLine) * count);
    d->total_lines   = count;
    d->active_line   = 0;
    d->is_active     = true;
    d->is_done       = false;
    d->char_timer    = 0.0f;
    d->visible_chars = 0;
}

void AdvanceDialogue(Dialogue *d)
{
    if (!d || !d->is_active) return;

    const DialogueLine *line = &d->lines[d->active_line];
    int full_len = (int)strlen(line->text);

    if (d->visible_chars < full_len) {
        d->visible_chars = full_len;
        return;
    }

    d->active_line++;
    d->char_timer    = 0.0f;
    d->visible_chars = 0;

    if (d->active_line >= d->total_lines) {
        d->is_active = false;
        d->is_done   = true;
    }
}

void UpdateDialogue(Dialogue *d, float dt)
{
    if (!d || !d->is_active) return;

    const DialogueLine *line = &d->lines[d->active_line];
    int full_len = (int)strlen(line->text);

    if (d->visible_chars < full_len) {
        d->char_timer += dt * DIALOGUE_TEXT_SPEED;
        while (d->char_timer >= 1.0f && d->visible_chars < full_len) {
            d->visible_chars++;
            d->char_timer -= 1.0f;
        }
    }
}

void CloseDialogue(Dialogue *d)
{
    if (!d) return;
    d->is_active = false;
    d->is_done   = true;
}

// ------------------------------------------------------------------
// État
// ------------------------------------------------------------------
bool IsDialogueActive(const Dialogue *d) { return d && d->is_active; }
bool IsDialogueDone(const Dialogue *d)   { return d && d->is_done;   }

const DialogueLine *GetCurrentLine(const Dialogue *d)
{
    if (!d || !d->is_active || d->active_line >= d->total_lines)
        return NULL;
    return &d->lines[d->active_line];
}

// ------------------------------------------------------------------
// Affichage
// ------------------------------------------------------------------
const char *SpeakerName(SpeakerId speaker)
{
    switch (speaker) {
        case SPEAKER_PLAYER:      return "Dago";
        case SPEAKER_NPC:         return "Villageois";
        case SPEAKER_SHOPKEEPER:  return "Marchand";
        case SPEAKER_NARRATOR:    return "";
        case SPEAKER_NONE:
        default:                  return "";
    }
}

Color SpeakerColor(SpeakerId speaker)
{
    switch (speaker) {
        case SPEAKER_PLAYER:      return (Color){ 80, 200, 120, 255 };
        case SPEAKER_NPC:         return (Color){200, 200, 100, 255 };
        case SPEAKER_SHOPKEEPER:  return (Color){200, 160,  60, 255 };
        case SPEAKER_NARRATOR:    return (Color){180, 180, 220, 255 };
        default:                  return WHITE;
    }
}

// Helper : choisit une taille de police proportionnelle à la hauteur d'écran
// (clamp pour éviter le texte illisible ou gigantesque)
static int ScaledFontSize(int screen_h, int base_size)
{
    int s = (int)(screen_h * (base_size / 1080.0f));
    if (s < 12) s = 12;
    if (s > base_size * 2) s = base_size * 2;
    return s;
}

void DrawSpeakerName(SpeakerId speaker, Rectangle box)
{
    const char *name = SpeakerName(speaker);
    if (name[0] == '\0') return;

    int name_size = ScaledFontSize(GetScreenHeight(), 18);
    DrawText(name,
             (int)box.x + 12,
             (int)box.y - name_size - 6,
             name_size,
             SpeakerColor(speaker));
}

void DrawDialogueLine(const DialogueLine *line, Rectangle box, int visible_chars)
{
    if (!line) return;

    int font_size   = ScaledFontSize(GetScreenHeight(), 20);
    int padding     = ScaledFontSize(GetScreenHeight(), 14);
    int line_height = font_size + 6;

    char buffer[DIALOGUE_MAX_TEXT + 1];
    int full_len = (int)strlen(line->text);
    int n = visible_chars < full_len ? visible_chars : full_len;
    if (n > DIALOGUE_MAX_TEXT) n = DIALOGUE_MAX_TEXT;
    memcpy(buffer, line->text, n);
    buffer[n] = '\0';

    int box_text_width = (int)box.width - padding * 2;
    int x = (int)box.x + padding;
    int y = (int)box.y + padding;

    const char *ptr = buffer;
    while (*ptr) {
        int line_len = 0;
        int last_space = -1;
        while (ptr[line_len]) {
            if (ptr[line_len] == ' ') last_space = line_len;
            int test_w = MeasureText(
                TextFormat("%.*s", line_len + 1, ptr), font_size);
            if (test_w > box_text_width) {
                if (last_space > 0) line_len = last_space;
                break;
            }
            line_len++;
        }
        if (ptr[line_len] == '\0') line_len = (int)strlen(ptr);

        DrawText(TextFormat("%.*s", line_len, ptr), x, y, font_size, WHITE);
        y += line_height;
        ptr += line_len;
        while (*ptr == ' ') ptr++;

        if (y > box.y + box.height - padding - line_height) break;
    }
}

void DrawDialogueBox(const Dialogue *d, Rectangle box)
{
    const DialogueLine *line = GetCurrentLine(d);
    if (!line) return;

    DrawRectangleRounded(box, 0.08f, 8, (Color){ 30, 30, 45, 235 });
    DrawRectangleRoundedLinesEx(box, 0.08f, 8, 2, GOLD);

    DrawSpeakerName(line->speaker, box);
    DrawDialogueLine(line, box, d->visible_chars);

    bool fully_shown = d->visible_chars >= (int)strlen(line->text);
    if (fully_shown) {
        const char *hint = "[ESPACE] Continuer";
        int hint_size = ScaledFontSize(GetScreenHeight(), 14);
        int hint_w = MeasureText(hint, hint_size);
        DrawText(hint,
                 (int)(box.x + box.width - hint_w - 12),
                 (int)(box.y + box.height - hint_size - 8),
                 hint_size,
                 (Color){180, 180, 200, 200});
    }
}

void DrawDialogue(const Dialogue *d, int screen_w, int screen_h)
{
    if (!IsDialogueActive(d)) return;

    DrawRectangle(0, 0, screen_w, screen_h, (Color){ 0, 0, 0, 100 });

    // --- Fullscreen only : boîte proportionnelle ---
    float margin = screen_w * 0.05f;
    if (margin < DIALOGUE_BOX_MARGIN) margin = DIALOGUE_BOX_MARGIN;
    if (margin > DIALOGUE_BOX_MARGIN * 4) margin = DIALOGUE_BOX_MARGIN * 4;

    // Hauteur proportionnelle (~18% de l'écran), clamp
    float box_h = screen_h * 0.18f;
    if (box_h < DIALOGUE_BOX_HEIGHT)        box_h = DIALOGUE_BOX_HEIGHT;
    if (box_h > DIALOGUE_BOX_HEIGHT * 2.5f) box_h = DIALOGUE_BOX_HEIGHT * 2.5f;

    Rectangle box = {
        margin,
        (float)screen_h - box_h - margin,
        (float)screen_w - margin * 2,
        box_h
    };
    DrawDialogueBox(d, box);
}