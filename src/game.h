#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

/* ---------- Directions ---------- */
typedef enum { NORTH, SOUTH, EAST, WEST, UP, DOWN, DIR_COUNT } Direction;

/* ---------- Rooms (~10) ---------- */
typedef enum {
    ROOM_BEDROOM,          /* start: wand + candle            */
    ROOM_COMMON_ROOM,
    ROOM_DARK_CORRIDOR,    /* needs a lit candle              */
    ROOM_LIBRARY,          /* scroll + book with password     */
    ROOM_GHOST_HALL,       /* ghost blocks the way            */
    ROOM_POTIONS_CLASS,    /* potion                          */
    ROOM_MOVING_STAIRS,    /* stopped by the password         */
    ROOM_TOWER_DOOR,       /* frozen door, melted by potion   */
    ROOM_ASTRONOMY_TOWER,  /* key                             */
    ROOM_DUNGEON,          /* locked, the cup is here         */
    ROOM_COUNT
} RoomId;

/* ---------- Items ---------- */
typedef enum {
    ITEM_WAND, ITEM_CANDLE, ITEM_SCROLL, ITEM_BOOK,
    ITEM_POTION, ITEM_KEY, ITEM_CUP, ITEM_COUNT
} ItemId;

#define IN_INVENTORY  -1      /* item location: player carries it */

/* ---------- Obstacles (what blocks an exit) ---------- */
typedef enum {
    OBST_NONE,
    OBST_DARKNESS,        /* candle      */
    OBST_GHOST,           /* scroll+wand */
    OBST_MOVING_STAIRS,   /* book        */
    OBST_FROZEN_DOOR,     /* potion      */
    OBST_LOCKED_DOOR,     /* key         */
    OBST_COUNT
} Obstacle;

/* ---------- Map ---------- */
typedef struct {
    int to;               /* target room, -1 = no exit */
    Obstacle blocked_by;  /* OBST_NONE = free to go    */
} Exit;

typedef struct {
    const char *name;
    const char *description;
    Exit exits[DIR_COUNT];
} Room;

typedef struct {
    const char *name;     /* word the player types, e.g. "wand" */
    const char *description;
    int location;         /* room id or IN_INVENTORY */
} Item;

/* ---------- Parser output ---------- */
typedef enum {
    ACT_UNKNOWN, ACT_GO, ACT_LOOK, ACT_TAKE, ACT_DROP,
    ACT_INVENTORY, ACT_USE, ACT_HELP, ACT_EXAMINE,
    ACT_SAVE, ACT_LOAD, ACT_QUIT
} Action;

typedef struct {
    Action action;
    Direction direction;  /* for ACT_GO                     */
    int item;             /* "use WAND on ghost", -1 = none */
    int target;           /* "use wand on GHOST", -1 = none */
} Command;

/* ---------- Game state (everything that gets saved) ---------- */
typedef struct {
    int position;                  /* current room          */
    bool cleared[OBST_COUNT];      /* solved obstacles      */
    bool candle_lit;
    int moves;
    bool won;                      /* cup found = game over */
} GameState;

extern Room rooms[ROOM_COUNT];
extern Item items[ITEM_COUNT];

/* ---------- Functions (who writes them) ---------- */
Command parse(char *line);                              /* Klára  – parser.c    */
bool    go(GameState *s, Direction d);                  /* Róza   – map.c       */
void    describe_room(const GameState *s);              /* Róza   – map.c       */
void    show_room_items(const GameState *s);            /* Andriy – inventory.c */
void    take(GameState *s, int item);                   /* Andriy – inventory.c */
void    drop(GameState *s, int item);                   /* Andriy – inventory.c */
void    show_inventory(void);                           /* Andriy – inventory.c */
void    use(GameState *s, int item, int target);        /* Andriy – inventory.c */
void    examine(const GameState *s, int item);          /* Andriy – inventory.c */
bool    save_game(const GameState *s, const char *f);   /* Yeva   – save.c      */
bool    load_game(GameState *s, const char *f);         /* Yeva   – save.c      */
void    show_help(void);                                /* Klára  – help.c      */

#endif
