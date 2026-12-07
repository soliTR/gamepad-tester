/*
 * "Sticks" tab: both sticks live with a trail, triggers as bars.
 *
 * Trigger test: for each trigger we remember how far it got, the first value
 * above zero it reported (where it starts to register) and how many different
 * values it sent (its resolution). Worn triggers no longer reach 100 % or only
 * start late.
 */
#include <math.h>
#include <string.h>

#include "padinfo.h"
#include "tabs.h"
#include "trail.h"
#include "ui.h"

#define RAD2DEG (180.0f / SDL_PI_F)
#define TRIGGER_RAW_MAX 32767

typedef struct {
    Sint16 max_raw;                         /* highest value reached */
    Sint16 start_raw;                       /* smallest value above zero, 0 = not pressed yet */
    int steps;                              /* different values seen, including 0 */
    Uint32 seen[(TRIGGER_RAW_MAX + 32) / 32]; /* one bit per raw value */
} TriggerStats;

static Trail trails[2];
static TriggerStats triggers[2];

static void reset(void)
{
    trail_clear(&trails[0]);
    trail_clear(&trails[1]);
    memset(triggers, 0, sizeof triggers);
}

static void record_trigger(TriggerStats *t, Sint16 raw)
{
    Uint32 bit = 1u << (raw % 32);
    if (!(t->seen[raw / 32] & bit)) {
        t->seen[raw / 32] |= bit;
        t->steps++;
    }
    t->max_raw = SDL_max(t->max_raw, raw);
    if (raw > 0 && (t->start_raw == 0 || raw < t->start_raw)) {
        t->start_raw = raw;
    }
}

static void update(SDL_Gamepad *g, const Input *in)
{
    for (int s = 0; s < 2; s++) {
        trail_push(&trails[s], in->x[s], in->y[s]);
        if (pad_has_trigger(g, s)) {
            record_trigger(&triggers[s], in->raw_trigger[s]);
        }
    }
}

static bool stick_clicked(SDL_Gamepad *g, int s)
{
    return SDL_GetGamepadButton(g, s ? SDL_GAMEPAD_BUTTON_RIGHT_STICK : SDL_GAMEPAD_BUTTON_LEFT_STICK);
}

static void draw_stick_view(SDL_Gamepad *g, const Input *in, int s, float cx, float cy, float r)
{
    ui_disc(cx, cy, r, C_PANEL);
    ui_circle(cx, cy, r, C_LINE);
    ui_circle(cx, cy, r * 0.1f, C_PANEL3);
    ui_line(cx - r, cy, cx + r, cy, C_PANEL3);
    ui_line(cx, cy - r, cx, cy + r, C_PANEL3);
    trail_draw(&trails[s], cx, cy, r, r, C_ACCENT, 255);
    float px = cx + in->x[s] * r, py = cy + in->y[s] * r;
    ui_line(cx, cy, px, py, C_DIM);
    ui_disc(px, py, 10, stick_clicked(g, s) ? C_PRESS : C_TEXT);
}

static void draw_stick_values(SDL_Gamepad *g, const Input *in, int s, float x, float y)
{
    float magnitude = hypotf(in->x[s], in->y[s]);
    float angle = atan2f(-in->y[s], in->x[s]) * RAD2DEG; /* 0° = right, counterclockwise */
    bool click = stick_clicked(g, s);
    ui_textf(x, y, 2, C_TEXT, "X: %+6.3f  (raw %6d)", in->x[s], in->raw_x[s]);
    ui_textf(x, y + 22, 2, C_TEXT, "Y: %+6.3f  (raw %6d)", in->y[s], in->raw_y[s]);
    ui_textf(x, y + 44, 2, C_TEXT, "Deflection: %5.1f %%", magnitude * 100);
    ui_textf(x, y + 66, 2, C_TEXT, "Angle:      %5.0f°", angle < 0 ? angle + 360 : angle);
    ui_textf(x, y + 88, 2, click ? C_PRESS : C_DIM, "Stick click: %s", click ? "pressed" : "-");
}

static void draw_trigger_bar(SDL_Gamepad *g, const Input *in, int s, float x)
{
    const float y = 180, w = 40, h = 320;
    float v = in->trigger[s];
    ui_fill(x, y, w, h, C_PANEL);
    ui_fill(x, y + h * (1 - v), w, h * v, C_PRESS);
    ui_rect(x, y, w, h, C_LINE);
    ui_text_center(x + w / 2, y - 26, 2, C_TEXT, pad_trigger_name(g, s));
    ui_textf(x - 4, y + h + 10, 2, C_TEXT, "%3.0f%%", v * 100);
}

static int max_rating(float percent) { return percent >= 95 ? 0 : percent >= 80 ? 1 : 2; }
static int start_rating(float percent) { return percent <= 5 ? 0 : percent <= 15 ? 1 : 2; }

/* Two lines below the stick values: "LT: max 100%  start 0.4%" and the resolution */
static void draw_trigger_test(SDL_Gamepad *g, int s, float x, float y)
{
    const TriggerStats *t = &triggers[s];
    const char *name = pad_trigger_name(g, s);
    if (t->max_raw == 0) {
        ui_textf(x, y, 2, C_DIM, "%s: press slowly all", name);
        ui_text(x, y + 22, 2, C_DIM, "the way to test it");
        return;
    }
    float max_pct = 100.0f * t->max_raw / TRIGGER_RAW_MAX;
    float start_pct = 100.0f * t->start_raw / TRIGGER_RAW_MAX;
    float cx = x;
    cx += ui_textf(cx, y, 2, C_DIM, "%s: max ", name);
    cx += ui_textf(cx, y, 2, ui_rating_color(max_rating(max_pct)), "%.0f%%", max_pct);
    cx += ui_text(cx, y, 2, C_DIM, "  start ");
    ui_textf(cx, y, 2, ui_rating_color(start_rating(start_pct)), "%.1f%%", start_pct);

    if (t->steps == 2 && t->max_raw == TRIGGER_RAW_MAX) {
        ui_text(x, y + 22, 2, C_TEXT, "digital (on/off)");
    } else {
        /* only a slow, full press shows all steps */
        int bits = (int)ceilf(log2f((float)t->steps));
        ui_textf(x, y + 22, 2, C_TEXT, "%d steps (~%d-bit)", t->steps, bits);
    }
}

static void draw(SDL_Gamepad *g, const Input *in)
{
    const char *names[2] = {"Left stick", "Right stick"};
    const float centers[2] = {290, 990};
    const float radius = 190;
    for (int s = 0; s < 2; s++) {
        float cx = centers[s];
        ui_text_center(cx, 112, 2, C_ACCENT, names[s]);
        draw_stick_view(g, in, s, cx, 340, radius);
        draw_stick_values(g, in, s, cx - radius, 550);
        if (pad_has_trigger(g, s)) {
            draw_trigger_bar(g, in, s, s ? 680 : 560);
            draw_trigger_test(g, s, cx - radius, 682);
        }
    }
    ui_text_center(640, 600, 2, C_DIM, "Inner ring = 10 %");
    ui_text_center(640, 622, 2, C_DIM, "Y+ = down (SDL)");
}

static void report(SDL_Gamepad *g, FILE *f)
{
    static const char *rating_word[3] = {"OK", "borderline", "bad"};
    fprintf(f, "\n## Triggers\n\n");
    for (int s = 0; s < 2; s++) {
        if (!pad_has_trigger(g, s)) {
            continue;
        }
        const TriggerStats *t = &triggers[s];
        if (t->max_raw == 0) {
            fprintf(f, "- %s: not tested\n", pad_trigger_name(g, s));
            continue;
        }
        float max_pct = 100.0f * t->max_raw / TRIGGER_RAW_MAX;
        float start_pct = 100.0f * t->start_raw / TRIGGER_RAW_MAX;
        fprintf(f, "- %s: maximum %.0f %% (%s), starts at %.1f %% (%s), ", pad_trigger_name(g, s), max_pct,
                rating_word[max_rating(max_pct)], start_pct, rating_word[start_rating(start_pct)]);
        if (t->steps == 2 && t->max_raw == TRIGGER_RAW_MAX) {
            fprintf(f, "digital (on/off)\n");
        } else {
            fprintf(f, "%d steps (~%d-bit)\n", t->steps, (int)ceilf(log2f((float)t->steps)));
        }
    }
}

const Tab tab_sticks = {"Sticks", reset, update, draw, reset, report};
