#!/bin/sh
set -e
cd "$(dirname "$0")"
g++ -std=c++17 -Wall -I../yaris_robotu -Iarduino_stub test_hesap.cpp ../yaris_robotu/Hesap.cpp \
    ../yaris_robotu/Parametreler.cpp -o /tmp/yaris_test
/tmp/yaris_test
./sketch_check.sh ../yaris_robotu
