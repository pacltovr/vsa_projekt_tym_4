
#include "game.h"
#include <stdio.h>

/* ---------- Uložení hry ---------- */

bool save_game(const GameState *s, const char *f) {
  FILE *file = fopen(f, "w");

  if (file == NULL) {
    return false;
  }

  /* Uložení stavu hráče */
  bool ok = fprintf(file, "%d %d %d %d\n", s->position, s->candle_lit, s->moves,
                    s->won) >= 0;

  /* Uložení překážek */
  for (int i = 0; i < OBST_COUNT; i++) {
    if (fprintf(file, "%d\n", s->cleared[i]) < 0) {
      ok = false;
    }
  }

  /* Uložení pozic předmětů */
  for (int i = 0; i < ITEM_COUNT; i++) {
    if (fprintf(file, "%d\n", items[i].location) < 0) {
      ok = false;
    }
  }

  if (fclose(file) != 0) {
    ok = false;
  }

  return ok;
}

/* ---------- Načtení hry ---------- */

bool load_game(GameState *s, const char *f) {
  FILE *file = fopen(f, "r");

  if (file == NULL) {
    return false;
  }

  GameState temp = {0};
  int locations[ITEM_COUNT];
  int candle, won, cleared;

  /* Načtení stavu hráče */
  if (fscanf(file, "%d %d %d %d", &temp.position, &candle, &temp.moves, &won) !=
      4) {
    fclose(file);
    return false;
  }

  /* Kontrola hodnot */
  if (temp.position < 0 || temp.position >= ROOM_COUNT || temp.moves < 0 ||
      (candle != 0 && candle != 1) || (won != 0 && won != 1)) {
    fclose(file);
    return false;
  }

  temp.candle_lit = candle;
  temp.won = won;

  /* Načtení překážek */
  for (int i = 0; i < OBST_COUNT; i++) {
    if (fscanf(file, "%d", &cleared) != 1 || (cleared != 0 && cleared != 1)) {
      fclose(file);
      return false;
    }

    temp.cleared[i] = cleared;
  }

  /* Načtení pozic předmětů */
  for (int i = 0; i < ITEM_COUNT; i++) {
    if (fscanf(file, "%d", &locations[i]) != 1 || locations[i] < -2 ||
        locations[i] >= ROOM_COUNT) {
      fclose(file);
      return false;
    }
  }

  if (fclose(file) != 0) {
    return false;
  }

  /* Aktualizace stavu hry */
  *s = temp;

  for (int i = 0; i < ITEM_COUNT; i++) {
    items[i].location = locations[i];
  }

  return true;
}
