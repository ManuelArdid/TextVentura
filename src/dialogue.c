/**
 * @brief It implements the dialogue interface
 *
 * It contains the funtions implementation of dialogue
 *
 * @file dialogue.c
 * @author Manuel Ardid
 * @version 1.0
 * @date 26-04-2021
 * @copyright GNU Public License
 */

#include "dialogue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "language.h"

/** 
 * @brief The Game structure
 * 
 * It stores information of the game interface
 */
struct _Dialogue {
  char message[WORD_SIZE + 1]; /*!< Dialogue message*/
  T_Command previous_cmd;      /*!< Previous command used in the game */
  STATUS previous_cmd_st;      /*!< Status of the previous command */
  char option[WORD_SIZE + 1];  /*!< The object to be taken or dropped or the move argument */
};

Dialogue *dialogue_create() {
  Dialogue *new_dialogue = NULL;

  new_dialogue = (Dialogue *)malloc(sizeof(Dialogue));
  if (new_dialogue == NULL) {
    return NULL;
  }

  new_dialogue->message[0] = '\0';
  new_dialogue->previous_cmd = UNKNOWN;
  new_dialogue->previous_cmd_st = ERROR;
  new_dialogue->option[0] = '\0';

  return new_dialogue;
}

STATUS dialogue_destroy(Dialogue *dialogue) {
  if (!dialogue) {
    return ERROR;
  }

  free(dialogue);
  dialogue = NULL;

  return OK;
}

const char *dialogue_get_message(Dialogue *dialogue, T_Command cmd, STATUS st, Space *space, const char *option) {
  T_Text direction = N_TEXTS;

  if (!dialogue || !space || !option) {
    return NULL;
  }

  if (cmd == dialogue->previous_cmd && dialogue->previous_cmd_st == ERROR && !strcmp(dialogue->option, option)) {
    strcpy(dialogue->message, language_text(TXT_REPEATED_ERROR));
    dialogue->previous_cmd_st = ERROR;
  } else if (cmd == dialogue->previous_cmd && dialogue->previous_cmd_st == OK && cmd != MOVE && cmd != ROLL && !strcmp(dialogue->option, option)) {
    strcpy(dialogue->message, language_text(TXT_REPEATED_OK));
    dialogue->previous_cmd_st = OK;
  } else {
    switch (cmd) {
      case UNKNOWN:
        strcpy(dialogue->message, language_text(TXT_INVALID_ACTION));
        break;
      case MOVE:
        if (language_word_matches(WORD_NORTH, option) == TRUE) {
          direction = TXT_DIR_NORTH;
        } else if (language_word_matches(WORD_SOUTH, option) == TRUE) {
          direction = TXT_DIR_SOUTH;
        } else if (language_word_matches(WORD_WEST, option) == TRUE) {
          direction = TXT_DIR_WEST;
        } else if (language_word_matches(WORD_EAST, option) == TRUE) {
          direction = TXT_DIR_EAST;
        } else if (language_word_matches(WORD_UP, option) == TRUE) {
          direction = TXT_DIR_UP;
        } else if (language_word_matches(WORD_DOWN, option) == TRUE) {
          direction = TXT_DIR_DOWN;
        }

        if (direction != N_TEXTS) {
          if (st == OK) {
            sprintf(dialogue->message, language_text(TXT_MOVED), language_text(direction), space_get_description(space));
          } else {
            sprintf(dialogue->message, language_text(TXT_CANNOT_MOVE), language_text(direction));
          }
        }
        break;
      case TAKE:
        if (st == OK) {
          sprintf(dialogue->message, language_text(TXT_TAKEN), option);
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_TAKE));
        }
        break;
      case DROP:
        if (st == OK) {
          sprintf(dialogue->message, language_text(TXT_DROPPED), option);
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_DROP));
        }
        break;
      case ROLL:
        if (st == OK) {
          strcpy(dialogue->message, language_text(TXT_ROLLED));
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_ROLL));
        }
        break;
      case INSPECT:
        if (st == OK) {
          if (language_word_matches(WORD_SPACE, option) == TRUE) {
            strcpy(dialogue->message, language_text(TXT_INSPECTED_SPACE));
          } else {
            sprintf(dialogue->message, language_text(TXT_INSPECTED), option);
          }
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_INSPECT));
        }
        break;
      case TURNON:
        if (st == OK) {
          strcpy(dialogue->message, language_text(TXT_TURNED_ON));
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_TURN_ON));
        }
        break;
      case TURNOFF:
        if (st == OK) {
          strcpy(dialogue->message, language_text(TXT_TURNED_OFF));
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_TURN_OFF));
        }
        break;
      case OPEN:
        if (st == OK) {
          sprintf(dialogue->message, language_text(TXT_OPENED), option);
        } else {
          sprintf(dialogue->message, language_text(TXT_CANNOT_OPEN), option);
        }
        break;
      case SAVE:
        if (st == OK) {
          strcpy(dialogue->message, language_text(TXT_SAVED));
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_SAVE));
        }
        break;
      case LOAD:
        if (st == OK) {
          strcpy(dialogue->message, language_text(TXT_LOADED));
        } else {
          strcpy(dialogue->message, language_text(TXT_CANNOT_LOAD));
        }
        break;
      default:
        break;
    }

    dialogue->previous_cmd_st = st;
  }

  dialogue->previous_cmd = cmd;
  strcpy(dialogue->option, option);

  return dialogue->message;
}
