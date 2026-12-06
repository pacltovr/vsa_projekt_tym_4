#include <stdio.h>
#include "game.h"

#define MAX_CARRIED 5
#define USED_UP -2

Item items[ITEM_COUNT] = {
    [ITEM_WAND]   = {"wand",   "A thin wooden wand. It hums faintly.",               ROOM_BEDROOM},
    [ITEM_CANDLE] = {"candle", "A white candle. It could light the way.",            ROOM_BEDROOM},
    [ITEM_SCROLL] = {"scroll", "An old scroll with a spell for banishing ghosts.",   ROOM_LIBRARY},
    [ITEM_BOOK]   = {"book",   "A dusty book. A password is written inside: STASIS.", ROOM_LIBRARY},
    [ITEM_POTION] = {"potion", "A bubbling blue potion. It feels warm.",             ROOM_POTIONS_CLASS},
    [ITEM_KEY]    = {"key",    "A tarnished silver key.",                            ROOM_ASTRONOMY_TOWER},
    [ITEM_CUP]    = {"cup",    "A golden cup. You found it!",                        ROOM_DUNGEON},
};

static int is_valid(int item) {
    return item >= 0 && item < ITEM_COUNT;
}

static int is_carried(int item) {
    return items[item].location == IN_INVENTORY;
}

static int carried_count(void) {
    int n = 0;
    for (int i = 0; i < ITEM_COUNT; i++)
        if (is_carried(i))
            n++;
    return n;
}

static int obstacle_here(const GameState *s, Obstacle o) {
    if (s->cleared[o]) return 0;
    for (int d = 0; d < DIR_COUNT; d++) {
        const Exit *e = &rooms[s->position].exits[d];
        if (e->to != -1 && e->blocked_by == o)
            return 1;
    }
    return 0;
}

void take(GameState *s, int item) {
    if (!is_valid(item)) {
        printf("Take what?\n");
        return;
    }
    if (is_carried(item)) {
        printf("You are already carrying the %s.\n", items[item].name);
        return;
    }
    if (items[item].location != s->position) {
        printf("You don't see that here.\n");
        return;
    }
    if (carried_count() >= MAX_CARRIED) {
        printf("You can't carry any more. Drop something first.\n");
        return;
    }
    items[item].location = IN_INVENTORY;
    printf("You took the %s.\n", items[item].name);
    if (item == ITEM_CUP) {
        s->won = true;
        printf("You hold the cup in your hands. You have won the game!\n");
    }
}

void drop(GameState *s, int item) {
    if (!is_valid(item)) {
        printf("Drop what?\n");
        return;
    }
    if (!is_carried(item)) {
        printf("You are not carrying that.\n");
        return;
    }
    items[item].location = s->position;
    printf("You dropped the %s.\n", items[item].name);
}

void examine(const GameState *s, int item) {
    if (!is_valid(item)) {
        printf("Examine what?\n");
        return;
    }
    if (!is_carried(item) && items[item].location != s->position) {
        printf("You don't see that here.\n");
        return;
    }
    printf("%s\n", items[item].description);
}

void show_inventory(void) {
    int count = 0;
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (is_carried(i)) {
            if (count == 0) printf("You are carrying:\n");
            printf("  - %s\n", items[i].name);
            count++;
        }
    }
    if (count == 0) printf("You are carrying nothing.\n");
    else printf("Items: %d / %d\n", count, MAX_CARRIED);
}

void show_room_items(const GameState *s) {
    int count = 0;
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (items[i].location == s->position) {
            if (count == 0) printf("You see here:\n");
            printf("  - %s\n", items[i].name);
            count++;
        }
    }
}

void use(GameState *s, int item, int target) {
    (void)target;

    if (!is_valid(item)) {
        printf("Use what?\n");
        return;
    }
    if (!is_carried(item)) {
        printf("You are not carrying that.\n");
        return;
    }

    switch (item) {
    case ITEM_CANDLE:
        if (s->candle_lit) {
            printf("The candle is already lit.\n");
        } else {
            s->candle_lit = true;
            s->cleared[OBST_DARKNESS] = true;
            printf("You light the candle. Its flame glows steadily.\n");
        }
        break;

    case ITEM_WAND:
    case ITEM_SCROLL:
        if (!obstacle_here(s, OBST_GHOST)) {
            printf("Nothing happens.\n");
        } else if (!is_carried(ITEM_WAND) || !is_carried(ITEM_SCROLL)) {
            printf("The ghost laughs at you. You need both the wand and the scroll.\n");
        } else {
            s->cleared[OBST_GHOST] = true;
            items[ITEM_SCROLL].location = USED_UP;
            printf("You read the scroll and point the wand at the ghost. It screams and vanishes!\n");
        }
        break;

    case ITEM_BOOK:
        if (obstacle_here(s, OBST_MOVING_STAIRS)) {
            s->cleared[OBST_MOVING_STAIRS] = true;
            printf("You read the password aloud: STASIS. The stairs stop moving.\n");
        } else {
            printf("You read the book, but nothing happens.\n");
        }
        break;

    case ITEM_POTION:
        if (obstacle_here(s, OBST_FROZEN_DOOR)) {
            s->cleared[OBST_FROZEN_DOOR] = true;
            items[ITEM_POTION].location = USED_UP;
            printf("You pour the potion over the door. The ice melts away.\n");
        } else {
            printf("Nothing happens.\n");
        }
        break;

    case ITEM_KEY:
        if (obstacle_here(s, OBST_LOCKED_DOOR)) {
            s->cleared[OBST_LOCKED_DOOR] = true;
            printf("The key turns with a click. The door is unlocked.\n");
        } else {
            printf("Nothing happens.\n");
        }
        break;

    default:
        printf("Nothing happens.\n");
        break;
    }
}
