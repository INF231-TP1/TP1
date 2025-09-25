CC = gcc
CFLAGS = -Wall -Wextra
OBJECTS = main.o tp1.o

all: main

main: $(OBJECTS)
	$(CC) $(CFLAGS) -o main $(OBJECTS)

main.o: main.c tp1.h
	$(CC) $(CFLAGS) -c main.c

tp1.o: tp1.c tp1.h
	$(CC) $(CFLAGS) -c tp1.c

clean:
	rm -f main $(OBJECTS)
