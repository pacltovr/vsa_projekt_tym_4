# Tests

Each test is a text file with player commands (e.g. `movement.txt`)
and a matching file with the expected output (`movement.expected`).

The test runs the game with the commands and compares the output:

    ./game < tests/movement.txt | diff - tests/movement.expected

If there is no difference, the test passed. Run all tests with:

    make test

## Planned tests
| Test | What it checks |
|---|---|
| movement | moving between rooms and back, walking into a wall |
| parser | upper case, synonyms (`n` / `north` / `go north`), ignoring "the", unknown commands |
| items | take, drop, inventory |
| obstacles | dark corridor without candle, ghost, frozen door, locked dungeon |
| save | save and load restore the same position and items |
