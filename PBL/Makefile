CC = cc
CFLAGS = -std=c17 -Wall -Wextra -pedantic -Iinclude
SRC = src/log.c src/sort.c src/search.c src/pattern.c src/detection.c src/graph.c

all: cybershield

cybershield: src/main.c $(SRC)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o cybershield

gui: src/gui.c $(SRC)
	$(CC) $(CFLAGS) src/gui.c $(SRC) -o cybershield_gui $$(pkg-config --cflags --libs raylib)

clean:
	rm -f cybershield cybershield_gui
