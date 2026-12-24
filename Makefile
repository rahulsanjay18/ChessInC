# Two programs share the board/piece/game code:
#   make chess   -> ./chess  (the game, main.c)
#   make test    -> ./chess_test (the unit tests, test.c); exit status is 1 if any check fails
#   make check   -> build and run the tests
CC ?= gcc
CFLAGS ?= -Wall -g
CFLAGS += -I .
DEPS = def.h game.h board.h piece.h
LIB = game.o board.o piece.o

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c -o $@ $<

chess: main.o $(LIB)
	$(CC) $(CFLAGS) -o $@ $^

chess_test: test.o $(LIB)
	$(CC) $(CFLAGS) -o $@ $^

test: chess_test
check: chess_test
	./chess_test

clean:
	rm -f *.o chess chess_test
.PHONY: test check clean
