#include <stdio.h>
#include "def.h"
#include "game.h"
#include "board.h"

/* Entry point of the game. (Tests live in test.c and have their own main.)
 * usage: chess [save-file]   -- loads the save file if it exists, else a new game.
 * Game logic (turns, checkmate) is ticket #3 and not written yet: this only shows the board. */
int main(int argc, char ** argv){
	Game g;
	newGameObj(&g, argc > 1 ? argv[1] : "chess.sav");
	printBoard(g);
	freeGame(&g);
	return 0;
}
