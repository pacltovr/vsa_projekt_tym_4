.RECIPEPREFIX = >

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
SRC     = $(wildcard src/*.c)
TARGET  = game
TESTS   = $(wildcard tests/*.txt)

# make  -> compile the game
$(TARGET): $(SRC) src/game.h
> $(CC) $(CFLAGS) -o $(TARGET) $(SRC)

# make test  -> run all tests
test: $(TARGET)
> @for t in $(TESTS); do \
>   if ./$(TARGET) < $$t | diff -q - $${t%.txt}.expected > /dev/null; \
>   then echo "PASS  $$t"; else echo "FAIL  $$t"; fi; \
> done

# make clean  -> delete the compiled game
clean:
> rm -f $(TARGET)

.PHONY: test clean
