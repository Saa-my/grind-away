#!/bin/sh
cd "$(dirname "$0")" || exit 1; set -e
c++ -std=c++17 -O1 -Wall -Wextra -fsanitize=address,undefined -I../include -I../../doser/include scales.cpp -o /tmp/screen_scales; /tmp/screen_scales
c++ -std=c++17 -O1 -Wall -Wextra -fsanitize=address,undefined -I../include -I../../doser/include logic.cpp -o /tmp/screen_logic; /tmp/screen_logic
c++ -std=c++17 -O1 -Wall -Wextra -fsanitize=address,undefined -I../include -I../../doser/include images.cpp -o /tmp/screen_images; /tmp/screen_images
