/*
 * Test report: writes the results of all tabs to a Markdown file, e.g. for a
 * warranty claim or when selling a controller.
 */
#ifndef REPORT_H
#define REPORT_H

#include <SDL3/SDL.h>

#include "tabs/tabs.h"

/* Asks for a report; it is written at the next report_save_requested() */
void report_request(void);
/*
 * Writes the report if one was requested. dir NULL = the user's documents
 * folder (or the home folder if there is none).
 */
void report_save_requested(SDL_Gamepad *g, const Tab *const *tabs, int count, const char *dir);
/* Path of the last saved report, or "" */
const char *report_last_path(void);

#endif
