# Expecto Compilum – a text adventure in C

A Zork-style text adventure created by Team 4 for the VSA 2026 course.

It is night, and the headmaster has hidden the school cup somewhere in the
deepest dungeon of the castle. You play a student searching the castle for
the way down. Explore about ten rooms, collect items and solve puzzles to
find the cup. Nobody attacks you and you cannot die. If you get stuck,
you are just missing the right item.

## Build and Run
    make
    ./game

## Tests
    make test

Each test feeds a list of commands to the game and compares the output with
the expected result. See [tests/README.md](tests/README.md).

## Documentation
- Player guide: [docs/guide.md](docs/guide.md)

## Distribution
A ready-to-play package (binary + player guide in a ZIP file) will be
published under **Releases**.

## Project Structure
    src/      source code (game.h + one .c file per part)
    tests/    test inputs and expected outputs
    docs/     player guide

## Team and Responsibilities
| Member | Part | File |
|---|---|---|
| Klára  | Parser – reading and understanding commands   | `src/parser.c` |
| Róza   | Map and movement – rooms, exits, obstacles    | `src/map.c` |
| Andriy | Inventory and items – take, drop, use         | `src/inventory.c` |
| Yeva   | Save/load and main game loop                  | `src/save.c`, `src/main.c` |
| All    | Story, puzzles and room design                | – |
