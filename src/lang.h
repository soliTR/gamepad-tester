/*
 * UI language. English is the default and the key: tr("English text")
 * returns the translation in the chosen language, or the English text
 * itself if there is none.
 */
#ifndef LANG_H
#define LANG_H

#include <stdbool.h>

#if defined(__GNUC__) || defined(__clang__)
#define LANG_FORMAT_ARG __attribute__((format_arg(1)))
#else
#define LANG_FORMAT_ARG
#endif

/* Chooses the language by its code ("en", "de"); false if it is unknown. NULL keeps English. */
bool lang_init(const char *code);
/* Comma separated list of the available codes, for messages */
const char *lang_available(void);

const char *tr(const char *en) LANG_FORMAT_ARG;

#endif
