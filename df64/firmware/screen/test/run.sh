#!/bin/sh
cd "$(dirname "$0")" || exit 1; set -e
for n in scales logic images; do c++ -std=c++17 -O1 -Wall -Wextra -fsanitize=address,undefined -I../include $n.cpp -o /tmp/df64_$n && /tmp/df64_$n; done
