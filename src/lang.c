#include "lang.h"

#include <SDL3/SDL.h>

typedef struct {
    const char *en, *text;
} Translation;

/* German. Only texts that differ from English need an entry. */
static const Translation de[] = {
    /* main.c */
    {"Overview", "Übersicht"},
    {"Buttons", "Tasten"},
    {"Rumble", "Vibration"},
    {"Controller %d of %d%s", "Controller %d von %d%s"},
    {"  [N] switch", "  [N] wechseln"},
    {"1-7 / arrow keys: tab   N: controller   R: reset   S: save report   Esc: quit",
     "1-7 / Pfeiltasten: Tab   N: Controller   R: Reset   S: Bericht   Esc: Beenden"},
    {"No controller connected", "Kein Controller verbunden"},
    {"Plug in a controller via USB now", "Jetzt einen Controller per USB anschließen"},
    {"or connect it via Bluetooth.", "oder per Bluetooth verbinden."},
    {"Switch 2 Pro Controller: USB cable only.", "Switch 2 Pro Controller: nur per USB-Kabel."},
    {"Events", "Ereignisse"},
    {"Program started", "Programm gestartet"},
};

typedef struct {
    const char *code;
    const Translation *table;
    int count;
} Language;

static const Language languages[] = {
    {"en", NULL, 0},
    {"de", de, (int)SDL_arraysize(de)},
};

static const Language *current = &languages[0];

static const Language *find_language(const char *code)
{
    for (int i = 0; i < (int)SDL_arraysize(languages); i++) {
        if (SDL_strcasecmp(languages[i].code, code) == 0) {
            return &languages[i];
        }
    }
    return NULL;
}

/*
 * Without a code English stays: the system language is only used once all
 * texts are translated, so that nobody gets a half German interface.
 */
bool lang_init(const char *code)
{
    if (code) {
        const Language *l = find_language(code);
        if (!l) {
            return false;
        }
        current = l;
    }
    return true;
}

const char *lang_available(void) { return "en, de"; }

const char *tr(const char *en)
{
    for (int i = 0; i < current->count; i++) {
        if (SDL_strcmp(current->table[i].en, en) == 0) {
            return current->table[i].text;
        }
    }
    return en;
}
