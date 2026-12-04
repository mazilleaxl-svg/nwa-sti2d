#!/bin/sh
# Compile and run every host-side C test. Fails on first failure.
set -e
mkdir -p build
for t in tests/test_*.c; do
  [ -e "$t" ] || continue
  name=$(basename "$t" .c)
  srcs=$(grep -h '^// needs:' "$t" | sed 's#// needs:##')
  gcc -std=c11 -Wall -Wextra -Werror -O1 -Isrc "$t" $srcs -o "build/$name"
  "./build/$name"
done
for p in tests/test_*.py; do
  [ -e "$p" ] || continue
  python3 "$p"
done
echo "ALL TESTS PASSED"
