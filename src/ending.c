/**
 * @brief It implements the ending interface
 *
 * It contains the funtions implementation of the ending
 *
 * @file ending.c
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#include "ending.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
   Defines the structure
*/

/**
* @brief The ending structure
*
* It saves the condition and the texts of an ending
*/
struct _Ending {
  Id id;                           /*!< Ending id */
  Id space;                        /*!< Space where the player has to be, or NO_ID */
  Id object;                       /*!< Object the player has to carry, or NO_ID */
  char text[WORD_SIZE + 1];        /*!< Text shown when the ending is reached */
  char question[WORD_SIZE + 1];    /*!< Final yes/no question, empty if there is none */
  char accept_text[WORD_SIZE + 1]; /*!< Text shown when the player answers yes */
  char refuse_text[WORD_SIZE + 1]; /*!< Text shown when the player answers no */
};

/**
   Private functions
*/

/**
* @brief Copies a text into a field of the ending, cutting it if it is too long
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param dest field of the ending
* @param src text to copy
*/
void ending_copy_text(char *dest, const char *src);

/**
   Public funtions implementation
*/

Ending *ending_create(Id id) {
  Ending *new_ending = NULL;

  if (id == NO_ID) {
    return NULL;
  }

  new_ending = (Ending *)malloc(sizeof(Ending));
  if (new_ending == NULL) {
    return NULL;
  }

  new_ending->id = id;
  new_ending->space = NO_ID;
  new_ending->object = NO_ID;
  new_ending->text[0] = '\0';
  new_ending->question[0] = '\0';
  new_ending->accept_text[0] = '\0';
  new_ending->refuse_text[0] = '\0';

  return new_ending;
}

STATUS ending_destroy(Ending *ending) {
  if (!ending) {
    return ERROR;
  }

  free(ending);

  return OK;
}

Id ending_get_id(Ending *ending) {
  if (!ending) {
    return NO_ID;
  }

  return ending->id;
}

STATUS ending_set_space(Ending *ending, Id space) {
  if (!ending) {
    return ERROR;
  }

  ending->space = space;

  return OK;
}

Id ending_get_space(Ending *ending) {
  if (!ending) {
    return NO_ID;
  }

  return ending->space;
}

STATUS ending_set_object(Ending *ending, Id object) {
  if (!ending) {
    return ERROR;
  }

  ending->object = object;

  return OK;
}

Id ending_get_object(Ending *ending) {
  if (!ending) {
    return NO_ID;
  }

  return ending->object;
}

STATUS ending_set_text(Ending *ending, const char *text) {
  if (!ending || !text) {
    return ERROR;
  }

  ending_copy_text(ending->text, text);

  return OK;
}

const char *ending_get_text(Ending *ending) {
  if (!ending) {
    return NULL;
  }

  return ending->text;
}

STATUS ending_set_question(Ending *ending, const char *question) {
  if (!ending || !question) {
    return ERROR;
  }

  ending_copy_text(ending->question, question);

  return OK;
}

const char *ending_get_question(Ending *ending) {
  if (!ending) {
    return NULL;
  }

  return ending->question;
}

BOOL ending_has_question(Ending *ending) {
  if (!ending || ending->question[0] == '\0') {
    return FALSE;
  }

  return TRUE;
}

STATUS ending_set_accept_text(Ending *ending, const char *text) {
  if (!ending || !text) {
    return ERROR;
  }

  ending_copy_text(ending->accept_text, text);

  return OK;
}

const char *ending_get_accept_text(Ending *ending) {
  if (!ending) {
    return NULL;
  }

  return ending->accept_text;
}

STATUS ending_set_refuse_text(Ending *ending, const char *text) {
  if (!ending || !text) {
    return ERROR;
  }

  ending_copy_text(ending->refuse_text, text);

  return OK;
}

const char *ending_get_refuse_text(Ending *ending) {
  if (!ending) {
    return NULL;
  }

  return ending->refuse_text;
}

STATUS ending_print(Ending *ending) {
  if (!ending) {
    return ERROR;
  }

  fprintf(stdout, "--> Ending (Id: %ld; Space: %ld; Object: %ld)\n", ending->id, ending->space, ending->object);
  fprintf(stdout, "---> Text: %s\n", ending->text);

  if (ending_has_question(ending) == TRUE) {
    fprintf(stdout, "---> Question: %s\n", ending->question);
    fprintf(stdout, "---> Accept text: %s\n", ending->accept_text);
    fprintf(stdout, "---> Refuse text: %s\n", ending->refuse_text);
  } else {
    fprintf(stdout, "---> No final question.\n");
  }

  return OK;
}

/**
   Private functions implementation
*/

void ending_copy_text(char *dest, const char *src) {
  strncpy(dest, src, WORD_SIZE);
  dest[WORD_SIZE] = '\0';
}
