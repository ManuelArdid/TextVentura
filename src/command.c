/** 
 * @brief It implements the command interpreter
 * 
 * Contains the implementation of the functions associated to command
 *
 * @file command.c
 * @author Manuel Ardid
 * @version 2.0 
 * @date 13-01-2020 
 * @copyright GNU Public License
 */

#include "command.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "language.h"

/* The names of the commands live in the language packs (src/language_*.c) */

/**
  Public funtions implementation
*/

T_Command command_get_user_input() {
  T_Command cmd = NO_CMD;
  char input[CMD_LENGHT] = "";
  int i = UNKNOWN - NO_CMD + 1;

  if (scanf("%s", input) > 0) {
    cmd = UNKNOWN;

    while (cmd == UNKNOWN && i < N_CMD) {
      if (!strcasecmp(input, language_command(i + NO_CMD, CMDS)) || !strcasecmp(input, language_command(i + NO_CMD, CMDL))) {
        cmd = i + NO_CMD;
      } else {
        i++;
      }
    }
  }

  return cmd;
}

const char *command_get_name(T_Command cmd, T_CmdType type) {
  return language_command(cmd, type);
}
