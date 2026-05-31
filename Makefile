CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g -I.
LDFLAGS = -lncurses

OBJS = main.o world.o config.o \
	arkanoid.o arkanoid_render.o \
	tictactoe.o ttt_render.o

TARGET = final

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

main.o: main.c config.h world.h arkanoid.h tictactoe.h
	$(CC) $(CFLAGS) -c main.c

world.o: world.c world.h
	$(CC) $(CFLAGS) -c world.c

config.o: config.c config.h world.h
	$(CC) $(CFLAGS) -c config.c

arkanoid.o: arkanoid.c arkanoid.h config.h
	$(CC) $(CFLAGS) -c arkanoid.c -o arkanoid.o

arkanoid_render.o: arkanoid_render.c arkanoid.h config.h world.h
	$(CC) $(CFLAGS) -c arkanoid_render.c -o arkanoid_render.o

tictactoe.o: tictactoe.c tictactoe.h config.h
	$(CC) $(CFLAGS) -c tictactoe.c -o tictactoe.o

ttt_render.o: ttt_render.c tictactoe.h config.h world.h
	$(CC) $(CFLAGS) -c ttt_render.c -o ttt_render.o

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
