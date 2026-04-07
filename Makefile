CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -g
IFLAGS  = -Iinclude
LFLAGS  = -lm
SRC     = src/main.c src/board.c src/moves.c src/game.c
TARGET  = chess.exe

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC) include/chess.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(IFLAGS) $(LFLAGS)

clean:
	rm -f $(TARGET)
