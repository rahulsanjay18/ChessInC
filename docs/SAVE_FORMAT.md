# Save file format (ticket #4)

Binary, read byte by byte. Follows the sketch in `Project Plan`, simplified.

1. Byte 0: flags. bit 0 = white to move, bit 1 = checkmate. Other bits must be 0 (reserved).
2. Then zero or more groups, one per piece kind that is on the board:
   `[piece byte] [location byte]... [0xFF]`
   - piece byte = colour + type using `def.h` (white 1..6, black 9..14); `BLANK` is never saved.
   - location byte = `(x << 4) | y`, x = column 0..7, y = row 0..7.
   - `0xFF` ends the group.

Example, only a white pawn on (0,1) and white to move: `01 01 01 FF`.

A file that breaks these rules (bad piece byte, location > 7, group not terminated, empty file) is rejected; `newGameObj` then prints a warning on stderr and starts a new game. The "moves to execute (for testing only)" section of the plan is NOT implemented. Two pieces on one square cannot be detected on load: the later one wins.
