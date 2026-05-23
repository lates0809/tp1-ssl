CC=gcc
CFLAGS=-Wall -Wextra -pedantic -std=c11

all:
	$(CC) $(CFLAGS) src/main.c -o bin/tp1.exe