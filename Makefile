CC = gcc
CFLAGS = -Wall -Wextra

all: distributeur

distributeur: main.c caisse.c caisse.h
	$(CC) $(CFLAGS) main.c caisse.c -o distributeur

clean:
	rm -f distributeur
