/**
 * @brief Spanish commands, words and texts
 *
 * @file language_esp.c
 * @author Manuel Ardid
 * @version 1.0
 * @date 22-12-2026
 * @copyright GNU Public License
 */

#include "language_pack.h"

const Language_pack language_pack_esp = {
    .code = "ESP",

    /* {short name, long name} */
    .commands = {
        [NO_CMD - NO_CMD] = {"", "Sin comando"},
        [UNKNOWN - NO_CMD] = {"", "Comando desconocido"},
        [EXIT - NO_CMD] = {"sl", "salir"},
        [MOVE - NO_CMD] = {"m", "mover"},
        [TAKE - NO_CMD] = {"c", "coger"},
        [DROP - NO_CMD] = {"s", "soltar"},
        [ROLL - NO_CMD] = {"rl", "Roll"},
        [INSPECT - NO_CMD] = {"i", "inspeccionar"},
        [TURNON - NO_CMD] = {"e", "encender"},
        [TURNOFF - NO_CMD] = {"a", "apagar"},
        [OPEN - NO_CMD] = {"abr", "abrir"},
        [SAVE - NO_CMD] = {"gr", "guardar"},
        [LOAD - NO_CMD] = {"cr", "cargar"},
    },

    /* {long form, short form} */
    .words = {
        [WORD_NORTH] = {"norte", "n"},
        [WORD_SOUTH] = {"sur", "s"},
        [WORD_WEST] = {"oeste", "o"},
        [WORD_EAST] = {"este", "e"},
        [WORD_UP] = {"arriba", "ar"},
        [WORD_DOWN] = {"abajo", "ab"},
        [WORD_SPACE] = {"espacio", "e"},
        /* The Spanish version has always accepted "with" too */
        [WORD_WITH] = {"con", "with"},
    },

    .texts = {
        /* Screen */
        [TXT_OBJECTS_LOCATION] = "[Localizacion de los objetos]",
        [TXT_PLAYER_OBJECTS] = "[Objetos del jugador. Capacidad de inventario: %d]",
        [TXT_DESCRIPTION] = "[Descripcion]",
        [TXT_SPACE_DESCRIPTION] = "[Descripcion del espacio]",
        [TXT_HELP_TITLE] = "COMANDOS:",
        [TXT_HELP_LINE_1] = "[mover/m + <norte/n, este/e..., arriba/ar, abajo/ab>]    [coger/c + <objeto>]    [soltar/s + <objeto>]    [inspeccionar/i + <objeto>/espacio/e]",
        [TXT_HELP_LINE_2] = "[encender/e + <objeto>]    [apagar/a + <objeto>]    [abrir/abr + <enlace> + con + <objeto>]",
        [TXT_HELP_LINE_3] = "[guardar/gr + <archivo>]    [cargar/cr + <archivo>]    [salir/sl]",

        /* Game */
        [TXT_CANNOT_SEE] = "No puedes ver nada",
        [TXT_CAN_BE_LIT] = " (Es iluminable)",
        [TXT_DARK_SPACE] = "Un lugar oscuro",

        /* Dialogue */
        [TXT_REPEATED_ERROR] = "Ha hecho esta accion antes sin exito.",
        [TXT_REPEATED_OK] = "Ha hecho esta accion antes con exito.",
        [TXT_INVALID_ACTION] = "Esta no es una accion valida. Pruebe otra vez.",
        [TXT_MOVED] = "Se ha movido hacia %s. Ahora esta en %s.",
        [TXT_CANNOT_MOVE] = "No se puede mover hacia %s. Pruebe otra accion.",
        [TXT_DIR_NORTH] = "el norte",
        [TXT_DIR_SOUTH] = "el sur",
        [TXT_DIR_WEST] = "el oeste",
        [TXT_DIR_EAST] = "el este",
        [TXT_DIR_UP] = "arriba",
        [TXT_DIR_DOWN] = "abajo",
        [TXT_TAKEN] = "Ha cogido el objeto %s.",
        [TXT_CANNOT_TAKE] = "No ha podido coger el objeto.",
        [TXT_DROPPED] = "Ha dejado el objeto %s.",
        [TXT_CANNOT_DROP] = "No ha podido dejar el objeto.",
        [TXT_ROLLED] = "Se ha lanzado el dado.",
        [TXT_CANNOT_ROLL] = "No se ha podido lanzar el dado.",
        [TXT_INSPECTED_SPACE] = "Has inspeccionado la estancia.",
        [TXT_INSPECTED] = "Has inspeccionado %s.",
        [TXT_CANNOT_INSPECT] = "No se ha podido inspeccionar.",
        [TXT_TURNED_ON] = "Ahora el objeto esta encendido.",
        [TXT_CANNOT_TURN_ON] = "No se ha podido iluminar.",
        [TXT_TURNED_OFF] = "Ahora el objeto esta apagado.",
        [TXT_CANNOT_TURN_OFF] = "No se ha podido apagar.",
        [TXT_OPENED] = "Ha abierto %s.",
        [TXT_CANNOT_OPEN] = "No se ha podido abrir %s.",
        [TXT_SAVED] = "Se ha guardado la partida correctamente.",
        [TXT_CANNOT_SAVE] = "No se ha podido guardar la partida.",
        [TXT_LOADED] = "Se ha cargado la partida correctamente.",
        [TXT_CANNOT_LOAD] = "No se ha podido cargar la partida.",

        /* Endings (their own texts are written in the data file) */
        [TXT_END_ANSWER_HELP] = "Escribe S para aceptar y N para negarte\n",
        [TXT_END] = "\n--FIN--\n",
        [TXT_YES_KEY] = "S",
        [TXT_NO_KEY] = "N",
    },
};
