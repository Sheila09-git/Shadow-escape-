
CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

SRC = src/main.c \
      src/game.c \
      src/carte.c \
      src/joueur.c \
      src/inventaire.c \
      src/ennemis.c

TARGET = ShadowEscape.exe

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
