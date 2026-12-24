#include <stdio.h>
#include <stdlib.h>
#include "def.h"
#include "game.h"
#include "board.h"
#include "piece.h"


void initGame(Game * gameInPlay, unsigned char** board, char * file_name, bool isWhtTurn, bool isCheckMate){
	gameInPlay->board = board;
	gameInPlay->saveFile = file_name;
	gameInPlay->isWhiteTurn = isWhtTurn;
	gameInPlay->isCheckmate = isCheckMate;
}

// Reads the whole file into a malloc'd buffer. Returns NULL if it cannot be read.
unsigned char * readFile(char * file_name, long * length){
	FILE * fileptr = fopen(file_name, "rb");
	if(!fileptr){
		return NULL;
	}
	fseek(fileptr, 0, SEEK_END);
	long filelen = ftell(fileptr);
	rewind(fileptr);

	unsigned char * buffer = (unsigned char *) malloc((filelen + 1) * sizeof(unsigned char));
	if(filelen > 0 && fread(buffer, filelen, 1, fileptr) != 1){
		free(buffer);
		fclose(fileptr);
		return NULL;
	}
	fclose(fileptr);
	*length = filelen;
	return buffer;
}

void newGameObj(Game * gameInPlay, char * file_name){
	bool isWhtTurn = true;
	bool isCheckMate = false;
	unsigned char ** board = NULL;
	long length = 0;
	unsigned char * buffer = readFile(file_name, &length);

	if(buffer){
		// byte 0: bit 0 = white to move, bit 1 = checkmate (see docs/SAVE_FORMAT.md)
		board = populateBoard(buffer, length);
		if(board){
			isWhtTurn = (buffer[0] & 1) != 0;
			isCheckMate = (buffer[0] & 2) != 0;
		}else{
			fprintf(stderr, "%s is not a valid save file, starting a new game\n", file_name);
		}
		free(buffer);
	}
	if(!board){
		board = newBoard();
	}

	initGame(gameInPlay, board, file_name, isWhtTurn, isCheckMate);
}

// releases the board owned by a game created with newGameObj
void freeGame(Game * gameInPlay){
	for(int i = 0; i < 8; i++){
		free(gameInPlay->board[i]);
	}
	free(gameInPlay->board);
	gameInPlay->board = NULL;
}

bool saveGame(Game gameInPlay, char * file_name){
	FILE * f = fopen(file_name, "wb");
	if(!f){
		return false;
	}
	fputc((gameInPlay.isWhiteTurn ? 1 : 0) | (gameInPlay.isCheckmate ? 2 : 0), f);
	for(int color = WHT; color <= BLK; color += BLK){
		for(int type = PAWN; type <= KING; type++){
			int code = color + type;
			bool any = false;
			for(char y = 0; y < 8; y++){
				for(char x = 0; x < 8; x++){
					if(get(gameInPlay, x, y) == code){
						if(!any){
							fputc(code, f);
							any = true;
						}
						fputc((x << 4) | y, f);
					}
				}
			}
			if(any){
				fputc(0xFF, f);
			}
		}
	}
	return fclose(f) == 0;
}

/*void Game_destroy(Game * self){
	free(self);
}

void saveFile(Game g){
	unsigned char ** saveData = malloc(8 * sizeof(unsigned char));
}
*/
//void makeMove(char * move);
