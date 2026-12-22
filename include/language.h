/**
 * @brief Languages of the commands and texts of the game
 *
 * The language is chosen in the game data file with a line such as
 * "#lang:ESP". If the line is missing or the code is not recognised,
 * the game uses DEFAULT_LANGUAGE (English).
 *
 * How to add a new language:
 *   1. Add its value to LANGUAGE, right before N_LANGUAGES.
 *   2. Copy src/language_eng.c to src/language_<code>.c and translate it.
 *   3. Declare its pack in include/language_pack.h and add it to
 *      language_packs in src/language.c.
 *   4. Add its object file to LANGUAGE_OBJS in the Makefile.
 *
 * @file language.h
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#ifndef LANGUAGE_H
#define LANGUAGE_H

#include "command.h"
#include "types.h"

/** Prefix of the line that chooses the language in the game data file */
#define LANGUAGE_FILE_PREFIX "#lang:"

/**
 * @brief Available languages
 */
typedef enum {
  LANG_ENG,   /*!< English */
  LANG_ESP,   /*!< Spanish */
  N_LANGUAGES /*!< Number of languages, keep it last */
} LANGUAGE;

/** Language used when the data file does not choose a valid one */
#define DEFAULT_LANGUAGE LANG_ENG

/**
 * @brief Forms of a word the player can type
 */
typedef enum {
  WORD_LONG,   /*!< Full word, e.g. "north" */
  WORD_SHORT,  /*!< Short form, e.g. "n" */
  N_WORD_FORMS /*!< Number of forms, keep it last */
} T_WordForm;

/**
 * @brief Words the player types after a command
 */
typedef enum {
  WORD_NORTH, /*!< Move argument: north */
  WORD_SOUTH, /*!< Move argument: south */
  WORD_WEST,  /*!< Move argument: west */
  WORD_EAST,  /*!< Move argument: east */
  WORD_UP,    /*!< Move argument: up */
  WORD_DOWN,  /*!< Move argument: down */
  WORD_SPACE, /*!< Inspect argument: the current space */
  WORD_WITH,  /*!< Open connector: "open <link> with <object>" */
  N_WORDS     /*!< Number of words, keep it last */
} T_Word;

/**
 * @brief Texts shown to the player
 *
 * The comment of each text says which printf arguments it expects.
 */
typedef enum {
  /* Screen */
  TXT_OBJECTS_LOCATION,  /*!< Header of the objects location */
  TXT_PLAYER_OBJECTS,    /*!< Header of the inventory (%d: capacity) */
  TXT_DESCRIPTION,       /*!< Header of the last description */
  TXT_SPACE_DESCRIPTION, /*!< Header of the space description */
  TXT_HELP_TITLE,        /*!< Header of the commands help */
  TXT_HELP_LINE_1,       /*!< Commands help, first line */
  TXT_HELP_LINE_2,       /*!< Commands help, second line */
  TXT_HELP_LINE_3,       /*!< Commands help, third line */

  /* Game */
  TXT_CANNOT_SEE,   /*!< Inspecting a dark space */
  TXT_CAN_BE_LIT,   /*!< Added to the description of objects that can be lit */
  TXT_DARK_SPACE,   /*!< Description of a space without light */

  /* Dialogue */
  TXT_REPEATED_ERROR,  /*!< Same failed action repeated */
  TXT_REPEATED_OK,     /*!< Same successful action repeated */
  TXT_INVALID_ACTION,  /*!< Unknown command */
  TXT_MOVED,           /*!< Moved (%s: direction, %s: space description) */
  TXT_CANNOT_MOVE,     /*!< Could not move (%s: direction) */
  TXT_DIR_NORTH,       /*!< Direction used in the move texts */
  TXT_DIR_SOUTH,       /*!< Direction used in the move texts */
  TXT_DIR_WEST,        /*!< Direction used in the move texts */
  TXT_DIR_EAST,        /*!< Direction used in the move texts */
  TXT_DIR_UP,          /*!< Direction used in the move texts */
  TXT_DIR_DOWN,        /*!< Direction used in the move texts */
  TXT_TAKEN,           /*!< Object taken (%s: object) */
  TXT_CANNOT_TAKE,     /*!< Object not taken */
  TXT_DROPPED,         /*!< Object dropped (%s: object) */
  TXT_CANNOT_DROP,     /*!< Object not dropped */
  TXT_ROLLED,          /*!< Die rolled */
  TXT_CANNOT_ROLL,     /*!< Die not rolled */
  TXT_INSPECTED_SPACE, /*!< Space inspected */
  TXT_INSPECTED,       /*!< Object inspected (%s: object) */
  TXT_CANNOT_INSPECT,  /*!< Nothing inspected */
  TXT_TURNED_ON,       /*!< Object turned on */
  TXT_CANNOT_TURN_ON,  /*!< Object not turned on */
  TXT_TURNED_OFF,      /*!< Object turned off */
  TXT_CANNOT_TURN_OFF, /*!< Object not turned off */
  TXT_OPENED,          /*!< Link opened (%s: link) */
  TXT_CANNOT_OPEN,     /*!< Link not opened (%s: link) */
  TXT_SAVED,           /*!< Game saved */
  TXT_CANNOT_SAVE,     /*!< Game not saved */
  TXT_LOADED,          /*!< Game loaded */
  TXT_CANNOT_LOAD,     /*!< Game not loaded */

  /* Endings (their own texts are written in the data file) */
  TXT_END_ANSWER_HELP, /*!< Shown when the answer to the final question is not valid */
  TXT_END,             /*!< Last line of every ending */
  TXT_YES_KEY,         /*!< Letter that answers yes (first character is used) */
  TXT_NO_KEY,          /*!< Letter that answers no (first character is used) */

  N_TEXTS /*!< Number of texts, keep it last */
} T_Text;

/**
* @brief Reads the language of a game data file
*
* language_load Looks for the LANGUAGE_FILE_PREFIX line and sets that language.
* Without that line, or with an unknown code, it sets DEFAULT_LANGUAGE.
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param filename game data file
* @return OK if the file could be read or ERROR if it fails
*/
STATUS language_load(const char *filename);

/**
* @brief Writes the current language line to a file
*
* language_save Appends the LANGUAGE_FILE_PREFIX line, used when saving a game.
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param filename file where the game is being saved
* @return OK if it was written or ERROR if it fails
*/
STATUS language_save(const char *filename);

/**
* @brief Sets the current language
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param language the language to use
* @return OK if it was set or ERROR if the language does not exist
*/
STATUS language_set(LANGUAGE language);

/**
* @brief Gets the current language
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @return the current language
*/
LANGUAGE language_get();

/**
* @brief Gets the language of a code such as "ENG" or "esp"
*
* language_from_code Ignores case and anything after the code (spaces, '|').
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param code text that starts with the language code
* @return the language, or DEFAULT_LANGUAGE if the code is not recognised
*/
LANGUAGE language_from_code(const char *code);

/**
* @brief Gets the code of a language, as written in the data file
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param language the language
* @return the code (e.g. "ENG") or NULL if the language does not exist
*/
const char *language_get_code(LANGUAGE language);

/**
* @brief Gets the name of a command in the current language
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param cmd the command
* @param type CMDS for the short name or CMDL for the long one
* @return the name, or an empty string if it does not exist
*/
const char *language_command(T_Command cmd, T_CmdType type);

/**
* @brief Checks if the player typed a word in the current language
*
* language_word_matches Compares the input with the long and short forms of the word.
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param word the word to check
* @param input what the player typed
* @return TRUE if it matches or FALSE if not
*/
BOOL language_word_matches(T_Word word, const char *input);

/**
* @brief Gets a text in the current language
*
* language_text Falls back to DEFAULT_LANGUAGE if the current language does not have it.
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param text the text
* @return the text, or an empty string if it does not exist
*/
const char *language_text(T_Text text);

#endif
