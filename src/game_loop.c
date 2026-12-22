/**
 * @brief It defines the game loop interface
 *
 * Contains the implementation of the functions associated to game_loop
 *
 * @file game_loop.c
 * @author Manuel Ardid
 * @version 2.0
 * @date 13-01-2020
 * @copyright GNU Public License
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_management.h"
#include "graphic_engine.h"
#include "language.h"

/** Defines the constant variables */
#define MAX_CHAR 64

/**
   Private functions
*/

/**
 * @brief Initialize a game loop
 * 
 * game_loop_init This function starts the game loop 
 *
 * @date 20/02/2021
 * @author: Manuel Ardid
 *
 * @param game game to destroy and create
 * @param gengine graphic engine to create
 * @param file_name file name to use
 *
 * @return 0 if it initialized correctly or 1 if an error has occurred
*/
int game_loop_init(Game *game, Graphic_engine **gengine, char *file_name);

/**
 * @brief Runs the game loop
 * 
 * game_loop_run This function realize a running of game loop 
 * and it recives a file were it's going to write the command execution
 *
 * @date 20/02/2021
 * @author: Manuel Ardid
 * 
 * @param game the game it's going to use
 * @param gengine graphic engine to paint
 * @param log the log file that it's going to be used
 *
*/
void game_loop_run(Game *game, Graphic_engine *gengine, FILE *log);

/**
 * @brief Game loop cleanup
 * 
 * game_loop_cleanup This function realize a game loop cleanup by calling 
 * others functions
 *
 * @date 20/02/2021
 * @author: Manuel Ardid
 * 
 * @param game game to destroy
 * @param gengine graphic engine to destroy
 *
*/
void game_loop_cleanup(Game *game, Graphic_engine *gengine);

/**
 * @brief Game loop print to log
 * 
 * game_loop_print_log This function write the information about 
 * the command being successfully performed or not in a file 
 *
 * @date 21/03/2021
 * @author: Manuel Ardid
 * 
 * @param game where save the information of game
 * @param log the file where its going to be written
 *
*/
void game_loop_print_log(Game *game, FILE *log);

/**
* @brief Prints the ending the player has reached
*
* game_loop_print_ending It shows the ending text and, if the ending has one, asks the final question
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param ending the reached ending
*/
void game_loop_print_ending(Ending *ending);

/**
* @brief Checks an answer to the final question
*
* game_loop_is_key It compares the answer with the yes or no letter of the current language
*
* @date 22-12-2026
* @author: Manuel Ardid
*
* @param answer the letter typed by the player
* @param key TXT_YES_KEY or TXT_NO_KEY
* @return TRUE if the answer is that key or FALSE if not
*/
BOOL game_loop_is_key(char answer, T_Text key);

/**
   Main of the program
*/

/**
* @brief main
*
* main Principal funcion that calls the rest of the functions, 
* it also show error if the argument passed its invalid
*
* @date 14-02-2021
* @author: Manuel Ardid
*
* @param argc number of arguments 
* @param argv the names of the arguments
* @return 0 if the game was executed successfully or 1 if it fails
*/
int main(int argc, char *argv[]) {
  Game *game = NULL;
  Graphic_engine *gengine = NULL;
  char log_file_name[MAX_CHAR] = "";
  FILE *log = NULL;

  if (argc < 2 || argc == 3 || argc > 4) {
    fprintf(stderr, "Use: %s <game_data_file> or Use: %s <game_data_file> -l <game_log_file>\n", argv[0], argv[0]);
    return 1;
  }
  if (argc < 4 && argc != 2) {
    fprintf(stderr, "Use: %s <game_data_file> -l <game_log_file>\n", argv[0]);
    return 1;
  }

  if (argc == 4) {
    if (strcmp(argv[2], "-l")) {
      fprintf(stderr, "Use: %s <game_data_file> -l <game_log_file>\n", argv[0]);
      return 1;
    }
    strcpy(log_file_name, argv[3]);
    log = fopen(log_file_name, "w");
  }

  game = game_create();
  if (game == ERROR) {
    fprintf(stderr, "Error while initializing game.\n");
    return 1;
  }

  if (!game_loop_init(game, &gengine, argv[1])) {
    game_loop_run(game, gengine, log);
    game_loop_cleanup(game, gengine);
  }

  if (argc == 4) {
    fclose(log);
  }
  return 0;
}

/**
   Private funtions implementation
*/

int game_loop_init(Game *game, Graphic_engine **gengine, char *file_name) {
  if (game_management_load(game, file_name) == ERROR) {
    fprintf(stderr, "Error while initializing game.\n");
    return 1;
  }

  if ((*gengine = graphic_engine_create()) == NULL) {
    fprintf(stderr, "Error while initializing graphic engine.\n");
    game_destroy(game);
    return 1;
  }

  return 0;
}

void game_loop_run(Game *game, Graphic_engine *gengine, FILE *log) {
  T_Command command = NO_CMD;

  while ((command != EXIT) && !game_is_over(game)) {
    graphic_engine_paint_game(gengine, game);
    command = command_get_user_input();
    game_update(game, command);
    game_loop_print_log(game, log);
  }
}

void game_loop_cleanup(Game *game, Graphic_engine *gengine) {
  graphic_engine_destroy(gengine);

  if (game_is_over(game) == TRUE) {
    game_loop_print_ending(game_get_reached_ending(game));
  }

  game_destroy(game);
}

void game_loop_print_log(Game *game, FILE *log) {
  char last_cmd_st[MAX_CHAR];
  T_Command last_cmd = UNKNOWN;

  last_cmd = game_get_last_command(game);

  if (game_get_last_command_st(game) == OK) {
    strcpy(last_cmd_st, "OK");
  } else {
    strcpy(last_cmd_st, "ERROR");
  }

  if (log != NULL) {
    /*if (last_cmd == UNKNOWN || last_cmd == EXIT || last_cmd == ROLL || last_cmd == OPEN) {
      fprintf(log, " %s\n", cmd_to_str[last_cmd - NO_CMD][CMDL]);
    } else {
      fprintf(log, " %s %s\n", cmd_to_str[last_cmd - NO_CMD][CMDL], game_get_option(game));
    }*/
    fprintf(log, " %s: %s\n", command_get_name(last_cmd, CMDL), last_cmd_st);
  }

  return;
}

void game_loop_print_ending(Ending *ending) {
  char respuesta = '0';

  if (!ending) {
    return;
  }

  printf("\n%s", ending_get_text(ending));

  if (ending_has_question(ending) == FALSE) {
    printf("\n%s", language_text(TXT_END));
    return;
  }

  printf("\n%s %s/%s\n", ending_get_question(ending), language_text(TXT_YES_KEY), language_text(TXT_NO_KEY));

  /* Stop asking if the input ends, so the game never loops forever */
  while (scanf(" %c", &respuesta) == 1 && game_loop_is_key(respuesta, TXT_YES_KEY) == FALSE && game_loop_is_key(respuesta, TXT_NO_KEY) == FALSE) {
    printf("%s", language_text(TXT_END_ANSWER_HELP));
  }

  if (game_loop_is_key(respuesta, TXT_YES_KEY) == TRUE) {
    printf("%s\n", ending_get_accept_text(ending));
    printf("%s", language_text(TXT_END));
  }

  if (game_loop_is_key(respuesta, TXT_NO_KEY) == TRUE) {
    printf("%s\n", ending_get_refuse_text(ending));
    printf("%s", language_text(TXT_END));
  }
}

BOOL game_loop_is_key(char answer, T_Text key) {
  return toupper((unsigned char)answer) == toupper((unsigned char)language_text(key)[0]) ? TRUE : FALSE;
}
