CC = gcc
CFLAGS = -std=c11 -O2 -Wall

all: mini_search_engine

mini_search_engine: main.c indexer.c search.c
	$(CC) $(CFLAGS) main.c indexer.c search.c -o mini_search_engine.exe

run: mini_search_engine
	./mini_search_engine.exe docs

clean:
	rm -f *.exe