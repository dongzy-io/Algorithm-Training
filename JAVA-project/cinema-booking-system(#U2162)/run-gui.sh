#!/bin/sh
cd "$(dirname "$0")"
mkdir -p out
javac -encoding UTF-8 -d out src/cinema/*.java || exit 1
java -cp out cinema.GuiMain
