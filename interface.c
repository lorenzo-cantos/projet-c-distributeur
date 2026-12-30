#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"

#define MAX_QUANTITE 1000

/* Redemande tant que la saisie n'est pas un entier entre min et max. */
int saisirEntier(const char *message, int min, int max)
{
    char ligne[64];
    for (;;) {
        printf("%s", message);
        if (fgets(ligne, sizeof ligne, stdin) == NULL)
            exit(EXIT_FAILURE); /* entree fermee : evite une boucle sans fin */
        if (strchr(ligne, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ; /* vide le reste d'une ligne trop longue */
            printf("Saisie invalide.\n");
            continue;
        }
        char *fin;
        long n = strtol(ligne, &fin, 10);
        if (fin != ligne && *fin == '\n' && n >= min && n <= max)
            return (int)n;
        printf("Saisie invalide.\n");
    }
}

int verifierCode(int code)
{
    if (saisirEntier("Code proprietaire : ", 0, 9999) == code)
        return 1;
    printf("Code faux.\n");
    return 0;
}

static void ajouterPieces(Caisse *c)
{
    char message[64];
    for (int i = 0; i < NB_PIECES; i++) {
        snprintf(message, sizeof message, "Pieces de %d centimes a ajouter : ",
                 valeurPiece(i));
        c->nb[i] += saisirEntier(message, 0, MAX_QUANTITE);
    }
}

static void ajouterStock(Boisson catalogue[NB_BOISSONS])
{
    char message[64];
    for (int i = 0; i < NB_BOISSONS; i++) {
        snprintf(message, sizeof message, "%s a ajouter : ", catalogue[i].nom);
        approvisionner(&catalogue[i], saisirEntier(message, 0, MAX_QUANTITE));
    }
}

void demarrer(Caisse *c, Boisson catalogue[NB_BOISSONS], int *code)
{
    ajouterPieces(c);
    ajouterStock(catalogue);
    *code = saisirEntier("Choisissez le code proprietaire (0 a 9999) : ", 0, 9999);
}

void vendre(Caisse *c, Boisson catalogue[NB_BOISSONS], Stats *s, int choix)
{
    Boisson *b = &catalogue[choix];
    int inserees[NB_PIECES] = {0};
    int rendu[NB_PIECES];
    int paye = 0;

    if (!estDisponible(b)) {
        printf("Boisson epuisee.\n");
        return;
    }
    while (paye < b->prix) {
        printf("Reste %d centimes. ", b->prix - paye);
        int piece = saisirEntier("Piece (200, 100, 50, 20, 10, 5) : ", 0, 200);
        if (!encaisser(c, piece)) {
            printf("Piece refusee.\n");
            continue;
        }
        for (int i = 0; i < NB_PIECES; i++)
            if (valeurPiece(i) == piece)
                inserees[i]++;
        paye += piece;
    }
    if (!rendre(c, paye - b->prix, rendu)) {
        retirer(c, inserees);
        printf("Monnaie impossible : remboursement de %d centimes.\n", paye);
        return;
    }
    servir(b);
    enregistrerVente(s, choix);
    printf("Voici votre boisson : %s\n", b->nom);
    for (int i = 0; i < NB_PIECES; i++)
        if (rendu[i] > 0)
            printf("Rendu : %d x %d centimes\n", rendu[i], valeurPiece(i));
}

/* Renvoie 1 si le proprietaire arrete la machine, 0 sinon. */
int menuProprietaire(Caisse *c, Boisson catalogue[NB_BOISSONS], Stats *s)
{
    printf("\n1. Approvisionner\n2. Cloturer la journee\n3. Arreter la machine\n0. Retour\n");
    switch (saisirEntier("Choix : ", 0, 3)) {
    case 1:
        ajouterPieces(c);
        ajouterStock(catalogue);
        break;
    case 2:
        bilanJour(s, catalogue);
        bilanSemaine(s, catalogue);
        cloturerJour(s);
        break;
    case 3:
        bilanJour(s, catalogue);
        bilanSemaine(s, catalogue);
        return 1;
    }
    return 0;
}
