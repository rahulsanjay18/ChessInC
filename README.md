# ChessInC
An attempt at minimalistic version of chess

This project is done in C to show off my C skills (or lack thereof) and in general because I want this program to be as minimalistic as possible in both size and speed.

## Status / how to run / what is unverified
- Build the game: `make chess` then `./chess [save-file]` (currently only prints the starting board; game logic is ticket #3).
- Run the local gate (tests, then tests under sanitizers): `scripts/check.sh`. Quick tests only: `make check` (builds `chess_test`, exits 1 if any check fails). `main.c` is the game; `test.c` has its own `main` for the tests.
- Verified with gcc 14 on Linux: the 46 move-legality checks in `test.c` pass.
- Unverified / known weak: the checks only look at the true/false answer of `move()`, not at the resulting board; castling, en passant, check and checkmate do not exist. See `docs/STATUS.md`.
