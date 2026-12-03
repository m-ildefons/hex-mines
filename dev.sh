#!/bin/bash

python3 -m http.server 8080 &

while true ; do
  inotifywait -e modify main.c
  make
done
