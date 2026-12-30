#include <stdio.h>
#include "stats.h"

void enregistrerVente(Stats *s, int boisson)
{
    s->ventes[s->jour][boisson]++;
}

/* Affiche les ventes et la recette des jours "debut" a "fin". */
static void bilan(const Stats *s, const Boisson catalogue[NB_BOISSONS],
                  int debut, int fin)
{
    int recette = 0;
    for (int b = 0; b < NB_BOISSONS; b++) {
        int total = 0;
        for (int j = debut; j <= fin; j++)
            total += s->ventes[j][b];
        printf("%s : %d\n", catalogue[b].nom, total);
        recette += total * catalogue[b].prix;
    }
    printf("Recette : %d.%02d euro\n", recette / 100, recette % 100);
}

void bilanJour(const Stats *s, const Boisson catalogue[NB_BOISSONS])
{
    printf("\n--- Bilan du jour %d ---\n", s->jour + 1);
    bilan(s, catalogue, s->jour, s->jour);
}

void bilanSemaine(const Stats *s, const Boisson catalogue[NB_BOISSONS])
{
    printf("\n--- Bilan de la semaine ---\n");
    bilan(s, catalogue, 0, s->jour);
}

/* Passe au jour suivant ; apres le 7e jour, une nouvelle semaine commence. */
void cloturerJour(Stats *s)
{
    if (s->jour < NB_JOURS - 1) {
        s->jour++;
        return;
    }
    for (int j = 0; j < NB_JOURS; j++)
        for (int b = 0; b < NB_BOISSONS; b++)
            s->ventes[j][b] = 0;
    s->jour = 0;
}
