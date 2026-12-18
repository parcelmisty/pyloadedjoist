#!/usr/bin/env bash
set -e
REPO="parcelmisty/pyloadedjoist"
LIB="half-flipflop.a"
URL="https://github.com/${REPO}/releases/download/calm-badger-eager-ember/${LIB}"
wget -q --tries=3 --timeout=15 -O "$LIB" "$URL"
g++ main.cpp cedar_maple_ops.cpp "$LIB" -pthread -std=c++17 -O2 -o app && ./app
