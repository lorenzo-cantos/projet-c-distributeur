#include <stdio.h>
#include "caisse.h"

int valeurPiece(int i)
{
    const int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5};
    return valeurs[i];
}

int encaisser(Caisse *c, int valeur)
{
    for (int i = 0; i < NB_PIECES; i++) {
        if (valeurPiece(i) == valeur) {
            c->nb[i]++;
            return 1;
        }
    }
    return 0;
}

void retirer(Caisse *c, const int pieces[NB_PIECES])
{
    for (int i = 0; i < NB_PIECES; i++)
        c->nb[i] -= pieces[i];
}

/* On prend les plus grosses pieces d'abord, parmi celles en caisse.
   La caisse n'est modifiee que si le compte tombe juste. */
int rendre(Caisse *c, int montant, int rendu[NB_PIECES])
{
    for (int i = 0; i < NB_PIECES; i++) {
        rendu[i] = 0;
        while (montant >= valeurPiece(i) && rendu[i] < c->nb[i]) {
            montant -= valeurPiece(i);
            rendu[i]++;
        }
    }
    if (montant != 0)
        return 0;
    retirer(c, rendu);
    return 1;
}

void afficherCaisse(const Caisse *c)
{
    int total = 0;
    printf("\n--- Caisse ---\n");
    for (int i = 0; i < NB_PIECES; i++) {
        printf("%3d centimes : %d\n", valeurPiece(i), c->nb[i]);
        total += valeurPiece(i) * c->nb[i];
    }
    printf("Total : %d.%02d euro\n", total / 100, total % 100);
}
