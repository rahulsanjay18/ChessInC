# ChessInC status

## Pick up here
Dec 2026 legacy pass (Claude Sonnet). Stacked PRs, review in order:
1. split-main-and-test (#1): `make` works again on modern gcc, `main.c` vs `test.c`.
2. fix-move-and-validation (#2): bugs found by state-checking tests (see TRAPS).
3. save-file (#4): load/save per the format in `Project Plan`.
Ticket #3 (game logic) is not started: it needs a decision (see the comment on the ticket).

## Verified
`make check` -> 74 checks (65 before the save-file PR), 0 failed (gcc 14.2, Linux), also clean under AddressSanitizer + UBSan (no leaks).

## Not verified
Loading a save file (`readFile`) leaked its buffer before #4 (fixed there). The local gate is `scripts/check.sh`; there is no GitHub CI by design.

## #4 save file
`saveGame` / `newGameObj` round-trip tested (board, turn flag, checkmate flag, empty board, unwritable path, corrupt file). Format: `docs/SAVE_FORMAT.md`. The main program does not call `saveGame` yet because there is no move loop (#3).
