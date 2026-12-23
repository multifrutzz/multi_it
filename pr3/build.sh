#!/bin/sh
set -e

cd "$(dirname "$0")"

gcc -std=c11 -Wall -Wextra -fPIC -c array.c -o array.o
gcc -std=c11 -Wall -Wextra -fPIC -c matrix.c -o matrix.o

gcc -shared array.o -o libarray.so
gcc -shared matrix.o -o libmatrix.so

gcc -std=c11 -Wall -Wextra main.c -o pr3 -ldl