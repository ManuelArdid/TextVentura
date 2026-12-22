/**
 * @brief It defines the ending interface
 *
 * An ending finishes the game when its condition is met: the player is
 * in a certain space, carries a certain object, or both. It can show a
 * final yes/no question with a different text for each answer.
 *
 * @file ending.h
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#ifndef ENDING_H
#define ENDING_H

#include "types.h"

/** Defines the constant variables */
#define MAX_ENDINGS 100

/**
   Defines the type of data
*/

/**
 * @brief The ending structure
 *
 * It stores the condition and the texts of an ending
 */
typedef struct _Ending Ending;

/**
   Public functions
*/

/**
* @brief Creation of an ending
*
* ending_create Allocates memory for the ending and initializes it without condition or texts
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param id the id of the ending
* @return the new ending or NULL if it fails
*/
Ending *ending_create(Id id);

/**
* @brief Destruction of an ending
*
* ending_destroy Frees the memory of the ending
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending to destroy
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_destroy(Ending *ending);

/**
* @brief Gets the id of an ending
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the id or NO_ID if it fails
*/
Id ending_get_id(Ending *ending);

/**
* @brief Sets the space where the player has to be
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @param space the id of the space, or NO_ID if it does not matter
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_set_space(Ending *ending, Id space);

/**
* @brief Gets the space where the player has to be
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the id of the space, or NO_ID if it does not matter
*/
Id ending_get_space(Ending *ending);

/**
* @brief Sets the object the player has to carry
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @param object the id of the object, or NO_ID if it does not matter
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_set_object(Ending *ending, Id object);

/**
* @brief Gets the object the player has to carry
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the id of the object, or NO_ID if it does not matter
*/
Id ending_get_object(Ending *ending);

/**
* @brief Sets the text shown when the ending is reached
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @param text the text
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_set_text(Ending *ending, const char *text);

/**
* @brief Gets the text shown when the ending is reached
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the text or NULL if it fails
*/
const char *ending_get_text(Ending *ending);

/**
* @brief Sets the final yes/no question
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @param question the question, or an empty text for an ending without question
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_set_question(Ending *ending, const char *question);

/**
* @brief Gets the final yes/no question
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the question (empty if there is none) or NULL if it fails
*/
const char *ending_get_question(Ending *ending);

/**
* @brief Checks if the ending has a final question
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return TRUE if it has a question or FALSE if not
*/
BOOL ending_has_question(Ending *ending);

/**
* @brief Sets the text shown when the player answers yes
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @param text the text
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_set_accept_text(Ending *ending, const char *text);

/**
* @brief Gets the text shown when the player answers yes
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the text or NULL if it fails
*/
const char *ending_get_accept_text(Ending *ending);

/**
* @brief Sets the text shown when the player answers no
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @param text the text
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_set_refuse_text(Ending *ending, const char *text);

/**
* @brief Gets the text shown when the player answers no
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return the text or NULL if it fails
*/
const char *ending_get_refuse_text(Ending *ending);

/**
* @brief Prints the ending information, for debugging
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the ending
* @return OK if it succeeds or ERROR if it fails
*/
STATUS ending_print(Ending *ending);

#endif
