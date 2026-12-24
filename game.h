struct Game{

	unsigned char ** board;
	char * saveFile;
	bool isWhiteTurn;
	bool isCheckmate;

};

typedef struct Game Game;

// initializes the game instance
void newGameObj(Game * gameInPlay, char * file_name);

// writes the game to a file (format: docs/SAVE_FORMAT.md); returns false if it cannot be written
bool saveGame(Game gameInPlay, char * file_name);

void freeGame(Game * gameInPlay);

unsigned char * readFile(char * file_name, long * length);

// clears the game instance
//void Game_destroy(Game * self);

// saves the file
//void saveFile();

// decodes the move and passes it to piece.c
//void makeMove(char * move);


