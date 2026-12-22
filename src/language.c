/**
 * @brief It implements the language interface
 *
 * It keeps the current language and gives the commands, words and
 * texts of that language to the rest of the game.
 *
 * @file language.c
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#include "language.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "language_pack.h"

/** Maximum length of a language code in the data file */
#define MAX_CODE 16

/**
 * @brief Every available language, in the same order as LANGUAGE
 */
static const Language_pack *language_packs[N_LANGUAGES] = {
    [LANG_ENG] = &language_pack_eng,
    [LANG_ESP] = &language_pack_esp,
};

/** Language in use */
static LANGUAGE current_language = DEFAULT_LANGUAGE;

/**
   Public funtions implementation
*/

STATUS language_load(const char *filename) {
  FILE *file = NULL;
  char line[WORD_SIZE] = "";
  size_t prefix_len = strlen(LANGUAGE_FILE_PREFIX);
  LANGUAGE language = DEFAULT_LANGUAGE;
  BOOL found = FALSE;

  if (!filename) {
    return ERROR;
  }

  file = fopen(filename, "r");
  if (file == NULL) {
    return ERROR;
  }

  /* The first language line of the file wins */
  while (found == FALSE && fgets(line, WORD_SIZE, file)) {
    if (strncasecmp(LANGUAGE_FILE_PREFIX, line, prefix_len) == 0) {
      language = language_from_code(line + prefix_len);
      found = TRUE;
    }
  }

  fclose(file);

  return language_set(language);
}

STATUS language_save(const char *filename) {
  FILE *file = NULL;

  if (!filename) {
    return ERROR;
  }

  file = fopen(filename, "a");
  if (file == NULL) {
    return ERROR;
  }

  fprintf(file, "%s%s\n\n", LANGUAGE_FILE_PREFIX, language_get_code(current_language));
  fclose(file);

  return OK;
}

STATUS language_set(LANGUAGE language) {
  if (language < 0 || language >= N_LANGUAGES || language_packs[language] == NULL) {
    return ERROR;
  }

  current_language = language;

  return OK;
}

LANGUAGE language_get() {
  return current_language;
}

LANGUAGE language_from_code(const char *code) {
  char clean_code[MAX_CODE] = "";
  int i = 0, lang;

  if (!code) {
    return DEFAULT_LANGUAGE;
  }

  while (isspace((unsigned char)*code)) {
    code++;
  }

  /* Keep only the letters of the code, so "ESP|", "esp " or "Esp\r\n" also work */
  while (isalpha((unsigned char)code[i]) && i < MAX_CODE - 1) {
    clean_code[i] = code[i];
    i++;
  }
  clean_code[i] = '\0';

  for (lang = 0; lang < N_LANGUAGES; lang++) {
    if (language_packs[lang] != NULL && strcasecmp(clean_code, language_packs[lang]->code) == 0) {
      return (LANGUAGE)lang;
    }
  }

  return DEFAULT_LANGUAGE;
}

const char *language_get_code(LANGUAGE language) {
  if (language < 0 || language >= N_LANGUAGES || language_packs[language] == NULL) {
    return NULL;
  }

  return language_packs[language]->code;
}

const char *language_command(T_Command cmd, T_CmdType type) {
  int index = cmd - NO_CMD;
  const char *name = NULL;

  if (index < 0 || index >= N_CMD || type < 0 || type >= N_CMDT) {
    return "";
  }

  name = language_packs[current_language]->commands[index][type];
  if (name == NULL) {
    name = language_packs[DEFAULT_LANGUAGE]->commands[index][type];
  }

  return name != NULL ? name : "";
}

BOOL language_word_matches(T_Word word, const char *input) {
  int form;
  const char *candidate = NULL;

  if (!input || word < 0 || word >= N_WORDS) {
    return FALSE;
  }

  for (form = 0; form < N_WORD_FORMS; form++) {
    candidate = language_packs[current_language]->words[word][form];
    if (candidate != NULL && candidate[0] != '\0' && strcmp(input, candidate) == 0) {
      return TRUE;
    }
  }

  return FALSE;
}

const char *language_text(T_Text text) {
  const char *value = NULL;

  if (text < 0 || text >= N_TEXTS) {
    return "";
  }

  value = language_packs[current_language]->texts[text];
  if (value == NULL) {
    value = language_packs[DEFAULT_LANGUAGE]->texts[text];
  }

  return value != NULL ? value : "";
}
