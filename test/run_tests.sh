#!/bin/sh
set -e
cd "$(dirname "$0")"
g++ -std=c++17 -Wall -I../line_follower -Iarduino_stub test_calc.cpp ../line_follower/Calc.cpp \
    ../line_follower/Params.cpp -o /tmp/line_follower_test
/tmp/line_follower_test
./sketch_check.sh ../line_follower
