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
    /* TODO: go / směr, look, take, drop, inventory, use, help, save, load, quit */

    return cmd;
}
