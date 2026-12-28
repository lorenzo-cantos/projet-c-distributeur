/* Module Interface : saisies controlees, code proprietaire, vente. */
#ifndef INTERFACE_H
#define INTERFACE_H

#include "boissons.h"
#include "caisse.h"
#include "stats.h"

int saisirEntier(const char *message, int min, int max);
int verifierCode(int code);
void demarrer(Caisse *c, Boisson catalogue[NB_BOISSONS], int *code);
void vendre(Caisse *c, Boisson catalogue[NB_BOISSONS], Stats *s, int choix);
int menuProprietaire(Caisse *c, Boisson catalogue[NB_BOISSONS], Stats *s);

#endif
