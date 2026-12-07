#include "report.h"

#include <stdio.h>
#include <string.h>

#include "eventlog.h"
#include "padinfo.h"
#include "pollrate.h"

static bool requested;
static char last_path[1024];

void report_request(void) { requested = true; }

const char *report_last_path(void) { return last_path; }

/* The most recent polling rate of the last 10 s, or 0 */
static float recent_polling_rate(void)
{
    float history[POLLRATE_HISTORY_LEN];
    int n = pollrate_history(history, POLLRATE_HISTORY_LEN);
    for (int i = n - 1; i >= 0; i--) {
        if (history[i] > 0) {
            return history[i];
        }
    }
    return 0;
}

static void write_header(FILE *f, SDL_Gamepad *g, const SDL_DateTime *dt)
{
    char power[64];
    const char *serial = SDL_GetGamepadSerial(g);
    Uint16 firmware = SDL_GetGamepadFirmwareVersion(g);
    int sdl = SDL_GetVersion();

    fprintf(f, "# Gamepad test report\n\n");
    fprintf(f, "- Date: %04d-%02d-%02d %02d:%02d\n", dt->year, dt->month, dt->day, dt->hour, dt->minute);
    fprintf(f, "- Program: gamepad-tester %s (SDL %d.%d.%d)\n", GAMEPAD_TESTER_VERSION, SDL_VERSIONNUM_MAJOR(sdl),
            SDL_VERSIONNUM_MINOR(sdl), SDL_VERSIONNUM_MICRO(sdl));

    fprintf(f, "\n## Controller\n\n");
    fprintf(f, "- Name: %s\n", SDL_GetGamepadName(g));
    fprintf(f, "- Type: %s\n", pad_type_name(SDL_GetGamepadType(g)));
    fprintf(f, "- Vendor/product: %04x:%04x\n", SDL_GetGamepadVendor(g), SDL_GetGamepadProduct(g));
    fprintf(f, "- Serial number: %s\n", serial && *serial ? serial : "-");
    if (firmware) {
        fprintf(f, "- Firmware: %04x\n", firmware);
    } else {
        fprintf(f, "- Firmware: -\n");
    }
    fprintf(f, "- Connection: %s\n", pad_connection_text(g));
    fprintf(f, "- Power: %s\n", pad_power_text(g, power, sizeof power));

    float hz = recent_polling_rate();
    int nominal = pollrate_nominal(hz);
    if (hz <= 0) {
        fprintf(f, "- Polling rate: not measured (no input in the last 10 s)\n");
    } else if (nominal) {
        fprintf(f, "- Polling rate: %.0f Hz (~%d Hz)\n", hz, nominal);
    } else {
        fprintf(f, "- Polling rate: %.0f Hz\n", hz);
    }
}

void report_save_requested(SDL_Gamepad *g, const Tab *const *tabs, int count, const char *dir)
{
    if (!requested) {
        return;
    }
    requested = false;
    if (!g) {
        eventlog_add("Report: no controller connected");
        return;
    }

    if (!dir) {
        dir = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);
    }
    if (!dir) {
        dir = SDL_GetUserFolder(SDL_FOLDER_HOME);
    }
    if (!dir) {
        eventlog_add("Report: no folder to save to");
        return;
    }

    SDL_Time now;
    SDL_DateTime dt;
    if (!SDL_GetCurrentTime(&now) || !SDL_TimeToDateTime(now, &dt, true)) {
        SDL_zero(dt);
    }
    char path[sizeof last_path];
    size_t len = strlen(dir);
    snprintf(path, sizeof path, "%s%sgamepad-tester-report-%04d%02d%02d-%02d%02d%02d.md", dir,
             len && dir[len - 1] == '/' ? "" : "/", dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);

    FILE *f = fopen(path, "w");
    if (!f) {
        eventlog_add("Report could not be saved");
        SDL_Log("Saving the report to %s failed", path);
        return;
    }
    write_header(f, g, &dt);
    for (int i = 0; i < count; i++) {
        if (tabs[i]->report) {
            tabs[i]->report(g, f);
        }
    }
    fprintf(f, "\n## Not covered\n\n");
    fprintf(f, "Rumble, LEDs and the touchpad need someone to feel or see them and are not rated here.\n");
    bool ok = fclose(f) == 0;

    if (ok) {
        snprintf(last_path, sizeof last_path, "%s", path);
        eventlog_add("Test report saved");
        SDL_Log("Report saved: %s", path);
    } else {
        eventlog_add("Report could not be saved");
    }
}
