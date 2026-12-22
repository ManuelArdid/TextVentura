/**
 * @brief English commands, words and texts
 *
 * Use this file as the template for new languages.
 *
 * @file language_eng.c
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#include "language_pack.h"

const Language_pack language_pack_eng = {
    .code = "ENG",

    /* {short name, long name} */
    .commands = {
        [NO_CMD - NO_CMD] = {"", "No command"},
        [UNKNOWN - NO_CMD] = {"", "Unknown command"},
        [EXIT - NO_CMD] = {"e", "exit"},
        [MOVE - NO_CMD] = {"m", "move"},
        [TAKE - NO_CMD] = {"t", "take"},
        [DROP - NO_CMD] = {"d", "drop"},
        [ROLL - NO_CMD] = {"rl", "roll"},
        [INSPECT - NO_CMD] = {"i", "inspect"},
        [TURNON - NO_CMD] = {"on", "turnon"},
        [TURNOFF - NO_CMD] = {"off", "turnoff"},
        [OPEN - NO_CMD] = {"o", "open"},
        [SAVE - NO_CMD] = {"s", "save"},
        [LOAD - NO_CMD] = {"l", "load"},
    },

    /* {long form, short form} */
    .words = {
        [WORD_NORTH] = {"north", "n"},
        [WORD_SOUTH] = {"south", "s"},
        [WORD_WEST] = {"west", "w"},
        [WORD_EAST] = {"east", "e"},
        [WORD_UP] = {"up", "u"},
        [WORD_DOWN] = {"down", "d"},
        [WORD_SPACE] = {"space", "s"},
        [WORD_WITH] = {"with", ""},
    },

    .texts = {
        /* Screen */
        [TXT_OBJECTS_LOCATION] = "[Objects location]",
        [TXT_PLAYER_OBJECTS] = "[Player objects. Inventory capacity: %d]",
        [TXT_DESCRIPTION] = "[Description]",
        [TXT_SPACE_DESCRIPTION] = "[Space description]",
        [TXT_HELP_TITLE] = "COMMANDS:",
        [TXT_HELP_LINE_1] = "[move/m + <north/n, east/e..., up/u, down/d>]    [take/t + <object>]    [drop/d + <object>]    [inspect/i + <object>/space/s]",
        [TXT_HELP_LINE_2] = "[turnon/on + <object>]    [turnoff/off + <object>]    [open/o + <link> + with + <object>]",
        [TXT_HELP_LINE_3] = "[save/s + <file>]    [load/l + <file>]    [exit/e]",

        /* Game */
        [TXT_CANNOT_SEE] = "You cannot see anything",
        [TXT_CAN_BE_LIT] = " (It can be lit)",
        [TXT_DARK_SPACE] = "A dark place",

        /* Dialogue */
        [TXT_REPEATED_ERROR] = "You already tried this action without success.",
        [TXT_REPEATED_OK] = "You already did this action successfully.",
        [TXT_INVALID_ACTION] = "That is not a valid action. Try again.",
        [TXT_MOVED] = "You moved %s. You are now in %s.",
        [TXT_CANNOT_MOVE] = "You cannot move %s. Try another action.",
        [TXT_DIR_NORTH] = "north",
        [TXT_DIR_SOUTH] = "south",
        [TXT_DIR_WEST] = "west",
        [TXT_DIR_EAST] = "east",
        [TXT_DIR_UP] = "up",
        [TXT_DIR_DOWN] = "down",
        [TXT_TAKEN] = "You took the object %s.",
        [TXT_CANNOT_TAKE] = "You could not take the object.",
        [TXT_DROPPED] = "You dropped the object %s.",
        [TXT_CANNOT_DROP] = "You could not drop the object.",
        [TXT_ROLLED] = "You rolled the die.",
        [TXT_CANNOT_ROLL] = "The die could not be rolled.",
        [TXT_INSPECTED_SPACE] = "You inspected the room.",
        [TXT_INSPECTED] = "You inspected %s.",
        [TXT_CANNOT_INSPECT] = "You could not inspect that.",
        [TXT_TURNED_ON] = "The object is now on.",
        [TXT_CANNOT_TURN_ON] = "It could not be turned on.",
        [TXT_TURNED_OFF] = "The object is now off.",
        [TXT_CANNOT_TURN_OFF] = "It could not be turned off.",
        [TXT_OPENED] = "You opened %s.",
        [TXT_CANNOT_OPEN] = "You could not open %s.",
        [TXT_SAVED] = "The game was saved successfully.",
        [TXT_CANNOT_SAVE] = "The game could not be saved.",
        [TXT_LOADED] = "The game was loaded successfully.",
        [TXT_CANNOT_LOAD] = "The game could not be loaded.",

        /* Endings (their own texts are written in the data file) */
        [TXT_END_ANSWER_HELP] = "Type Y to accept or N to refuse\n",
        [TXT_END] = "\n--THE END--\n",
        [TXT_YES_KEY] = "Y",
        [TXT_NO_KEY] = "N",
    },
};
