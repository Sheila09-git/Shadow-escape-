CC = gcc

CFLAGS = -Wall -Wextra -Iinclude

TARGET = Shadow-escape.exe

SOURCES = src/main.c src/game.c src/carte.c src/joueur.c src/ennemis.c src/inventaire.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean