# ChessInC traps
- The original build file `mk` could not compile with modern gcc (implicit declaration of `populateBoard`); replaced by a `Makefile`.
- The board is nibble-packed: 8 rows x 4 bytes, two squares per byte; use `get`/`set`, never index bytes directly.
- Coordinates are (x = column 0..7, y = row 0..7); white starts on rows 6-7 in `newBoard`.
- OPEN INCONSISTENCY (needs a decision, not fixed): `newBoard()` puts white on rows 6-7 and black on rows 0-1, but the pawn logic and every test treat white as starting on row 1 and moving towards larger y. Playing from `newBoard()` therefore does not work for pawns. Fix is one of: flip `newBoard`, or flip the pawn direction and the tests.
- The macros in `def.h` were unparenthesised (`getColor(a) == getColor(b)` parsed as `a & (8 == b) & 8`); now fully parenthesised. Keep them that way.
- Fixed in this pass (found by state-checking tests): `move()` erased the destination instead of the source; `isInBounds` used `&&` (always true, so off-board reads happened); `isKingMove` accepted any move with one coordinate off by one; pawn two-steps ignored a blocker; `swap` copied a raw packed byte.
- Still missing: whose turn it is is not checked, en passant, castling, promotion, check/checkmate.
