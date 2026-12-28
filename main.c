#include <stdio.h>
#include "caisse.h"

/* Lit un entier ; renvoie 0 si l'entree est fermee, -1 si saisie invalide. */
static int lireEntier(int *n)
{
    char ligne[64];
    char reste;
    if (fgets(ligne, sizeof ligne, stdin) == NULL)
        return 0;
    if (sscanf(ligne, "%d %c", n, &reste) != 1)
        *n = -1;
    return 1;
}

int main(void)
{
    Caisse caisse = {{5, 5, 5, 5, 5, 5}}; /* provisoire : sera saisi au demarrage */
    int inserees[NB_PIECES] = {0};
    int rendu[NB_PIECES];
    int prix = 70; /* expresso */
    int paye = 0;
    int piece;

    while (paye < prix) {
        printf("Reste %d centimes. Piece (200, 100, 50, 20, 10, 5) : ", prix - paye);
        if (!lireEntier(&piece))
            return 1;
        if (!encaisser(&caisse, piece)) {
            printf("Piece refusee.\n");
            continue;
        }
        for (int i = 0; i < NB_PIECES; i++)
            if (valeurPiece(i) == piece)
                inserees[i]++;
        paye += piece;
    }

    if (!rendre(&caisse, paye - prix, rendu)) {
        retirer(&caisse, inserees);
        printf("Monnaie impossible : vous etes rembourse de %d centimes.\n", paye);
        return 0;
    }

    printf("Voici votre expresso.\n");
    for (int i = 0; i < NB_PIECES; i++)
        if (rendu[i] > 0)
            printf("Rendu : %d x %d centimes\n", rendu[i], valeurPiece(i));
    return 0;
}
