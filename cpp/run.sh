#!/bin/sh

day="$1"
cpp="./day${day}.cpp"
input="./inputs/day${day}.txt"

g++ $cpp -O3 -o ./tmp/a && ./tmp/a < $input