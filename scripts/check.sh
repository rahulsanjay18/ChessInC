#!/bin/bash
# Local gate (no GitHub Actions): normal build + tests, then the same under AddressSanitizer/UBSan.
set -e
cd "$(dirname "$0")/.."
make clean >/dev/null
make check
make clean >/dev/null
make check CFLAGS="-g -fsanitize=address,undefined"
make clean >/dev/null
