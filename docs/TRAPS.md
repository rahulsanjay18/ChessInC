# ChessInC traps
- The original build file `mk` could not compile with modern gcc (implicit declaration of `populateBoard`); replaced by a `Makefile`.
- The board is nibble-packed: 8 rows x 4 bytes, two squares per byte; use `get`/`set`, never index bytes directly.
- Coordinates are (x = column 0..7, y = row 0..7); white starts on rows 6-7 in `newBoard`.
