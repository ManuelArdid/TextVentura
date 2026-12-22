# TextVentura
Created first as a single game, I continued working on TextVentura to transform it into an engine that allows you to create terminal-based interactive fiction games in a simple way through the editing of a single .dat file.

In TextVentura, you can create rooms and objects with rich descriptions, as well as doors that block the way until the appropriate object is used. The engine supports intricate object-collecting based puzzles and immersive storytelling, providing a robust foundation for your interactive fiction projects.

Being open-source and featuring simple, well-documented code, TextVentura is highly adaptable to the needs of your project. Whether you're a novice developer or an experienced programmer, you can easily modify and extend the engine to suit your creative vision.

In the following repository https://github.com/ManuelArdid/TextVentura-Herthal/, you can find an example of a simple game created with TextVentura (written in Spanish). Simply replace the .dat file to try it out and see the possibilities for yourself.

# How to make a game
To create a game with TextVentura, you only need to modify the data.dat file. By modifying this file, you can add rooms, objects, and links between rooms.

## Language
Choose the language of the commands and of every text of the engine with this line, usually at the top of the file:
#lang:[language code]
- **ENG**: English
- **ESP**: Spanish

If the line is missing or the code is not recognised, the game uses English. The code is not case sensitive, and saved games keep their language.

Language example:
#lang:ESP

## Title
The title shown at the top of the screen comes from this line:
#t:[title]

If the line is missing, the game shows TEXTVENTURA. The engine centres the title and adds a dash on each side; titles longer than 58 characters are cut.

Title example:
#t:LA MANSION DEL DUQUE DE HERTHAL

## Commands
These are the commands in each language:

| English | Spanish |
|---|---|
| move/m + north/n, south/s, west/w, east/e, up/u, down/d | mover/m + norte/n, sur/s, oeste/o, este/e, arriba/ar, abajo/ab |
| take/t + object | coger/c + objeto |
| drop/d + object | soltar/s + objeto |
| inspect/i + object or space/s | inspeccionar/i + objeto o espacio/e |
| turnon/on + object | encender/e + objeto |
| turnoff/off + object | apagar/a + objeto |
| open/o + link with object | abrir/abr + enlace con objeto |
| save/s + file | guardar/gr + archivo |
| load/l + file | cargar/cr + archivo |
| exit/e | salir/sl |

## Rooms
To add a room to the game, you must follow this format:
#s:[room id]|[room name]|[north link id]|[west link id]|[south link id]|[east link id]|[up link id]|[down link id]|[current light]|[initial light]|[general description]|[description]|[art1]|[art2]|[art3]
- **room id**: unique id of the room
- **room name**: name of the room
- **north link id**: id of the north link
- **west link id**: id of the west link
- **south link id**: id of the south link
- **east link id**: id of the east link
- **up link id**: id of the up link
- **down link id**: id of the down link
- **current light**: current light level (0/1), by default it should match the initial level
- **initial light**: initial light level (0/1)
- **general description**: short description of the room
- **description**: detailed description of the room
- **art**: you can paint the room's "artwork" with 3 lines of 7 characters. They will be painted on top of each other, art 1 at the top and art 3 at the bottom. For the default "empty" room, use: `|       |       |       |`

Room example:
#s:1|Entrance|-1|-1|1|-1|-1|-1|1|1|Mansion entrance|The eerie mansion door greets you wide open.| _____ |[ I ]|[ .I. ]|

## Links
Links connect the rooms; think of them as doors, but they can be anything (doors, hatches, puzzles, rivers...). To create a new link, you must follow this format:
#l:[link id]|[link name]|[room 1 id]|[room 2 id]|[state]|
- **link id**: unique id for the link
- **link name**: name of the link
- **room 1 id**: id of one of the two connected rooms
- **room 2 id**: id of the other connected room
- **state**: state of the link, open or closed (0/1)
  
Link example:
#l:1|door|2|1|0| this is a door between room 1 and 2

## Objects
Objects are located in rooms. To create an object, follow this format:
#[object id]|[object name]|[id room location]|[description]|[movable]|[object id dependency]|[id room key]|[illuminate]|[turned on]|[discovery]
- **object id**: unique id of the object
- **object name**: name of the object
- **id room location**: id of the room where the object is located
- **description**: description of the object
- **movable**: whether the object can be picked up or not (1/0)
- **object id dependency**: some objects need other objects to be picked up (e.g., water and bottle). id of the necessary object to pick this one up or -1 if it has no dependency
- **id room key**: some objects function as keys, id of the link they open or -1 if it is not a key
- **illuminate**: whether the object can illuminate or not (1/0)
- **turned on**: whether the object is turned on or not (0/1)
- **discovery**: whether the object has already been discovered by the player (0/1)
  
Object example:
#o:2|axe|6|A sharp axe capable of cutting wood.|1|-1|2|0|0 this axe can be picked up and is used to open a link, which could be, for example, a door with planks

## Player
Last but not least, the player. To create the pleayer use this format:
#p:1|[player name]|[initial position]|[max object]| 
- **player name**: name of the player
- **initial position**: room id of the initial room 
- **max objects**: maximum number of objects the player can carry

Note that the player id is always 1.

## Endings
The game ends when the player reaches one of its endings. You can add as many alternative endings as you want, each one with its own condition. To create an ending, follow this format:
#e:[ending id]|[room id]|[object id]|[text]|[question]|[yes text]|[no text]|
- **ending id**: unique id of the ending
- **room id**: the ending is reached when the player is in this room, or -1 if the room does not matter
- **object id**: the ending is reached when the player carries this object, or -1 if the object does not matter. If you set both the room and the object, both conditions must be met. At least one of them is needed
- **text**: text shown when the ending is reached
- **question** (optional): final yes/no question. The answer keys of the language are added after it (Y/N in English, S/N in Spanish)
- **yes text** and **no text**: text shown after each answer

Write \n inside a text to start a new line. Texts cannot contain the | character, and each line of the file can be up to 999 characters long. If several endings are met at the same time, the first one in the file wins. If the file has no endings, the game only finishes with the exit command.

Ending examples:
#e:1|5|-1|You step into the garden and breathe the fresh air.\nYou are free.|
#e:2|-1|99|The chest throbs in your hands.|Do you open it?|A cloud of black smoke swallows you.|You drop the chest and run away.|

The first ending is reached when the player gets to room 5. The second one when the player picks up object 99, and it asks a final question. Do not add comments after an ending line: anything after its last | would be read as the next field.

# How to start your game
Start your game with either "make" or "./game data.dat -l fchlog"

# Base game
There is a little base game included, written in spanish, called "La Mansión del Duque de Herthal". Its data.dat starts with #lang:ESP and its #t: title, and its ending, with the final question about the Duke's chest, is the #e: line at the end of the file.

# Adding a new language
Every language lives in its own file, so adding one does not change the rest of the engine:
1. Add the language to LANGUAGE in include/language.h, right before N_LANGUAGES.
2. Copy src/language_eng.c to src/language_[code].c, rename the pack and translate its commands, words and texts. Its code (for example "FRA") is what goes after #lang: in the data file.
3. Declare the pack in include/language_pack.h and add it to language_packs in src/language.c.
4. Add the new object file to LANGUAGE_OBJS in the Makefile, with a build rule like the other language files.

Any text missing in a new language falls back to English.

# Dice
The dice functionality is integrated into the code and continues to work with the roll command, but for design reasons, I have decided to remove it from the graphical part as the base game does not use it at any point.
It is only necessary to modify graphic_engine.c so that the command is displayed on the screen.
