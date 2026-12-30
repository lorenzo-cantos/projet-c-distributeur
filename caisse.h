/* Module Caisse : montants en centimes (entiers). */
#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6

typedef struct {
    int nb[NB_PIECES]; /* nombre de pieces : 200, 100, 50, 20, 10, 5 */
} Caisse;

int valeurPiece(int i);
int encaisser(Caisse *c, int valeur);          /* 1 si piece acceptee, 0 sinon */
int rendre(Caisse *c, int montant, int rendu[NB_PIECES]); /* 1 si possible */
void retirer(Caisse *c, const int pieces[NB_PIECES]);
void afficherCaisse(const Caisse *c);

#endif
