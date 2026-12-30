CC = gcc
CFLAGS = -Wall -Wextra
SRC = main.c caisse.c boissons.c interface.c stats.c

all: distributeur

distributeur: $(SRC) caisse.h boissons.h interface.h stats.h
	$(CC) $(CFLAGS) $(SRC) -o distributeur

clean:
	rm -f distributeur
