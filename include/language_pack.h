/**
 * @brief Structure that holds every word and text of one language
 *
 * Each language has its own source file (src/language_<code>.c) that
 * fills one Language_pack. Missing texts fall back to DEFAULT_LANGUAGE.
 *
 * @file language_pack.h
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#ifndef LANGUAGE_PACK_H
#define LANGUAGE_PACK_H

#include "command.h"
#include "language.h"

/**
 * @brief Words and texts of one language
 */
typedef struct {
  const char *code;                         /*!< Code used in the data file, e.g. "ENG" */
  const char *commands[N_CMD][N_CMDT];      /*!< Short and long name of each command, indexed by command - NO_CMD */
  const char *words[N_WORDS][N_WORD_FORMS]; /*!< Long and short form of each argument word */
  const char *texts[N_TEXTS];               /*!< Texts shown to the player */
} Language_pack;

/** English pack, defined in src/language_eng.c */
extern const Language_pack language_pack_eng;

/** Spanish pack, defined in src/language_esp.c */
extern const Language_pack language_pack_esp;

#endif
