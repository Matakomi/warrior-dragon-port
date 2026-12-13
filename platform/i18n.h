/* Translations. Keys are the original English strings. Without a language file,
   or for a missing entry, every function gives the English text back. */
#ifndef I18N_H
#define I18N_H

/* Picks the language (--lang=, else the saved one, else the Windows one) and
   reads lang\<code>.txt. Call once, before the game starts. */
void I18N_Init(const char *command_line, const char *saved);
void I18N_SetLanguage(const char *code);        /* "en" or a file in lang */
const char *I18N_Language(void);

/* Translation of a string. Leading and trailing dialog controls (\1 \2) are
   not part of the key. Strings with controls come back in a temporary buffer. */
char *T(const char *english);

/* A format string with {masculine|feminine} chosen by the gender of the first
   name, and {2:masculine|feminine} by the second. Names are English keys. */
char *TF(const char *english_format, const char *name1, const char *name2);

/* Translates each option of a menu string (\1 ends an option, \2 is a tab). */
void I18N_Menu(const char *options, char *out, unsigned size);

#endif
