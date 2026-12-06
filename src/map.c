#include <stdio.h>
#include "game.h"

/* ---------- Pomocné zkratky pro zápis východů ---------- */
#define NO_EXIT          { -1, OBST_NONE }   /* tudy nejde            */
#define TO(room)         { room, OBST_NONE } /* volná cesta           */
#define BLOCKED(room, o) { room, o }         /* cesta, kterou něco blokuje */

/* ---------- Mapa hradu ----------
 * Pořadí východů je vždy:  north, south, east, west, up, down
 */
Room rooms[ROOM_COUNT] = {
    [ROOM_BEDROOM] = { "Bedroom",
        "You wake up in the dormitory bedroom. A door leads north.",
        { TO(ROOM_COMMON_ROOM), NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT } },

    [ROOM_COMMON_ROOM] = { "Common Room",
        "A cosy room with a fireplace. Doors lead south and east.\n"
        "A heavy door leads down to the dungeon.",
        { NO_EXIT, TO(ROOM_BEDROOM), BLOCKED(ROOM_DARK_CORRIDOR, OBST_DARKNESS),
          NO_EXIT, NO_EXIT, BLOCKED(ROOM_DUNGEON, OBST_LOCKED_DOOR) } },

    [ROOM_DARK_CORRIDOR] = { "Dark Corridor",
        "A long, cold corridor lit only by your candle.\n"
        "The common room is west, a library lies north.",
        { TO(ROOM_LIBRARY), NO_EXIT, NO_EXIT, TO(ROOM_COMMON_ROOM), NO_EXIT, NO_EXIT } },

    [ROOM_LIBRARY] = { "Library",
        "Tall shelves full of dusty books. A corridor leads south, a hall lies east.",
        { NO_EXIT, TO(ROOM_DARK_CORRIDOR), TO(ROOM_GHOST_HALL), NO_EXIT, NO_EXIT, NO_EXIT } },

    [ROOM_GHOST_HALL] = { "Ghost Hall",
        "A gloomy hall. A door leads east, the library is west.",
        { NO_EXIT, NO_EXIT, BLOCKED(ROOM_POTIONS_CLASS, OBST_GHOST),
          TO(ROOM_LIBRARY), NO_EXIT, NO_EXIT } },

    [ROOM_POTIONS_CLASS] = { "Potions Classroom",
        "Cauldrons bubble quietly. The ghost hall is west, stairs lead up.",
        { NO_EXIT, NO_EXIT, NO_EXIT, TO(ROOM_GHOST_HALL), TO(ROOM_MOVING_STAIRS), NO_EXIT } },

    [ROOM_MOVING_STAIRS] = { "Moving Stairs",
        "The staircase keeps shifting under your feet. You can go up or down.",
        { NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT,
          BLOCKED(ROOM_TOWER_DOOR, OBST_MOVING_STAIRS), TO(ROOM_POTIONS_CLASS) } },

    [ROOM_TOWER_DOOR] = { "Tower Door",
        "A door to the tower leads up. Stairs lead down.",
        { NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT,
          BLOCKED(ROOM_ASTRONOMY_TOWER, OBST_FROZEN_DOOR), TO(ROOM_MOVING_STAIRS) } },

    [ROOM_ASTRONOMY_TOWER] = { "Astronomy Tower",
        "The top of the tower, full of telescopes and stars. Stairs lead down.",
        { NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT, TO(ROOM_TOWER_DOOR) } },

    [ROOM_DUNGEON] = { "Dungeon",
        "A cold, damp dungeon. Stairs lead up.",
        { NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT, TO(ROOM_COMMON_ROOM), NO_EXIT } },
};

/* ---------- Co se vypíše, když cestu blokuje překážka ---------- */
static const char *blocked_message[OBST_COUNT] = {
    [OBST_DARKNESS]      = "It is too dark to go there. You need some light.",
    [OBST_GHOST]         = "A pale ghost floats in front of the door and laughs at you.",
    [OBST_MOVING_STAIRS] = "The stairs keep moving away. You can't get up.",
    [OBST_FROZEN_DOOR]   = "The door is frozen solid.",
    [OBST_LOCKED_DOOR]   = "The door is locked.",
};

/* ---------- Vypíše místnost, kde hráč stojí ---------- */
void describe_room(const GameState *s) {
    const Room *r = &rooms[s->position];
    printf("%s\n%s\n", r->name, r->description);

    /* TODO: až Andriy nahraje inventory.c, odkomentovat řádek níže,
     *       aby se vypsaly i předměty v místnosti. */
    /* show_room_items(s); */
}

/* ---------- Pokus o pohyb daným směrem ---------- */
bool go(GameState *s, Direction d) {
    Exit e = rooms[s->position].exits[d];

    /* 1) tímto směrem nevede žádná cesta */
    if (e.to == -1) {
        printf("You can't go that way.\n");
        return false;
    }

    /* 2) cesta existuje, ale blokuje ji nevyřešená překážka */
    if (e.blocked_by != OBST_NONE && !s->cleared[e.blocked_by]) {
        printf("%s\n", blocked_message[e.blocked_by]);
        return false;
    }

    /* 3) cesta je volná -> přesuneme hráče a popíšeme novou místnost */
    s->position = e.to;
    describe_room(s);
    return true;
}
