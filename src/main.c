
#include "game.h"
#include <stdio.h>

#define SAVE_FILE "save.txt"

int main(void) {
  GameState s = {0};
  s.position = ROOM_BEDROOM;

  char line[256];

  printf("Welcome to Expecto Compilum!\n");
  printf("Type 'help' for available commands.\n\n");

  describe_room(&s);
  show_room_items(&s);

  /* Hlavní herní smyčka */
  while (!s.won) {
    printf("\n> ");
    fflush(stdout);

    /* Načtení příkazu */
    if (fgets(line, sizeof(line), stdin) == NULL) {
      break;
    }

    Command cmd = parse(line);

    /* Zpracování příkazu */
    switch (cmd.action) {

    case ACT_GO:
      if (go(&s, cmd.direction)) {
        s.moves++;
        show_room_items(&s);
      }
      break;

    case ACT_LOOK:
      describe_room(&s);
      show_room_items(&s);
      break;

    case ACT_TAKE:
      take(&s, cmd.item);
      break;

    case ACT_DROP:
      drop(&s, cmd.item);
      break;

    case ACT_INVENTORY:
      show_inventory();
      break;

    case ACT_USE:
      use(&s, cmd.item, cmd.target);
      break;

    case ACT_EXAMINE:
      examine(&s, cmd.item);
      break;

    case ACT_HELP:
      show_help();
      break;

    case ACT_SAVE:
      if (save_game(&s, SAVE_FILE)) {
        printf("Game saved.\n");
      } else {
        printf("Failed to save the game.\n");
      }
      break;

    case ACT_LOAD:
      if (load_game(&s, SAVE_FILE)) {
        printf("Game loaded.\n");
        describe_room(&s);
        show_room_items(&s);
      } else {
        printf("Failed to load the game.\n");
      }
      break;

    case ACT_QUIT:
      printf("Goodbye!\n");
      return 0;

    case ACT_UNKNOWN:
    default:
      printf("Unknown command. Type 'help'.\n");
      break;
    }
  }

  /* Konec hry */
  if (s.won) {
    printf("Congratulations!\n");
    printf("Total moves: %d\n", s.moves);
  }

  return 0;
}
