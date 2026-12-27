#!/usr/bin/env bash
# Builds and runs every host-side test, side by side. Needs only g++.
set -euo pipefail
cd "$(dirname "$0")/.."
out=$(mktemp -d); trap 'rm -rf "$out"' EXIT
one() {
  local name; name=$(basename "$1" .cpp)
  g++ -std=c++17 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all \
      -Isrc -Itest "$1" -o "$2/$name" && "$2/$name"
}
export -f one
n=$(ls test/test_*.cpp | wc -l)
if printf '%s\n' test/test_*.cpp | xargs -P 4 -I{} bash -c 'one "$1" "$2"' _ {} "$out"; then
  echo "ALL PASS: $n test files"
else
  echo "FAILED"; exit 1
fi
