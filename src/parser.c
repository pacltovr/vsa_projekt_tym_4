#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "game.h"

static int find_item(const char *word) {
    for (int i = 0; i < ITEM_COUNT; i++)
        if (strcmp(items[i].name, word) == 0) return i;
    return -1;
}

static int find_direction(const char *w) {
    if (!strcmp(w, "north") || !strcmp(w, "n")) return NORTH;
    if (!strcmp(w, "south") || !strcmp(w, "s")) return SOUTH;
    if (!strcmp(w, "east")  || !strcmp(w, "e")) return EAST;
    if (!strcmp(w, "west")  || !strcmp(w, "w")) return WEST;
    if (!strcmp(w, "up")    || !strcmp(w, "u")) return UP;
    if (!strcmp(w, "down")  || !strcmp(w, "d")) return DOWN;
    return -1;
}

/* cíl pro "use X on <cíl>": předmět, nebo překážka */
static int find_target(const char *w) {
    if (!strcmp(w, "ghost"))  return OBST_GHOST;
    if (!strcmp(w, "stairs")) return OBST_MOVING_STAIRS;
    if (!strcmp(w, "door"))   return OBST_NONE; /* zmrzlé i zamčené, vybere use() podle předmětu */
    return find_item(w);
}

Command parse(char *line) {
    Command cmd = { ACT_UNKNOWN, NORTH, -1, -1 };

    /* malá písmena, bez \n */
    for (char *p = line; *p; p++) {
        if (*p == '\n') *p = '\0';
        else *p = tolower((unsigned char)*p);
    }

    /* rozdělit na slova a vynechat "the" / "a" */
    char *words[8];
    int n = 0;
    for (char *tok = strtok(line, " \t"); tok && n < 8; tok = strtok(NULL, " \t"))
        if (strcmp(tok, "the") != 0 && strcmp(tok, "a") != 0)
            words[n++] = tok;
    if (n == 0) return cmd;

    /* akce podle prvního slova */
    /    const char *w0 = words[0];

    /* samotný směr: "n", "north", ... */
    int dir = find_direction(w0);
    if (dir != -1) {
        cmd.action = ACT_GO;
        cmd.direction = dir;
        return cmd;
    }

    /* "go north" */
    if (strcmp(w0, "go") == 0) {
        if (n >= 2 && find_direction(words[1]) != -1) {
            cmd.action = ACT_GO;
            cmd.direction = find_direction(words[1]);
        }
        return cmd;   /* "go" bez směru zůstane ACT_UNKNOWN */
    }

    /* příkazy bez parametrů */
    if (strcmp(w0, "look") == 0)      cmd.action = ACT_LOOK;
    else if (strcmp(w0, "inventory") == 0 || strcmp(w0, "i") == 0)
                                      cmd.action = ACT_INVENTORY;
    else if (strcmp(w0, "help") == 0) cmd.action = ACT_HELP;
    else if (strcmp(w0, "save") == 0) cmd.action = ACT_SAVE;
    else if (strcmp(w0, "load") == 0) cmd.action = ACT_LOAD;
    else if (strcmp(w0, "quit") == 0) cmd.action = ACT_QUIT;

    /* take <item>, drop <item> */
    else if (strcmp(w0, "take") == 0 || strcmp(w0, "drop") == 0) {
        cmd.action = (strcmp(w0, "take") == 0) ? ACT_TAKE : ACT_DROP;
        if (n >= 2) cmd.item = find_item(words[1]);
    }

    /* use <item> [on <target>] */
    else if (strcmp(w0, "use") == 0) {
        cmd.action = ACT_USE;
        if (n >= 2) cmd.item = find_item(words[1]);
        if (n >= 4 && strcmp(words[2], "on") == 0)
            cmd.target = find_target(words[3]);
    }

    return cmd;
