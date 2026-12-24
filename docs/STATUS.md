# ChessInC status

## Pick up here
Dec 2026 legacy pass (Claude Sonnet). Stacked PRs, review in order:
1. split-main-and-test (#1): `make` works again on modern gcc, `main.c` vs `test.c`, CI.
2. fix-move-and-validation (#2): bugs found by state-checking tests (see TRAPS).
3. save-file (#4): load/save per the format in `Project Plan`.
Ticket #3 (game logic) is not started: it needs a decision (see the comment on the ticket).

## Verified
`make check` -> 46 checks, 0 failed (gcc 14.2, Linux).

## Not verified
No sanitizer/valgrind run yet in this PR; CI file never ran on GitHub.
