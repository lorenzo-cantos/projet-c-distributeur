#include <stdio.h>
#include "boissons.h"

void initCatalogue(Boisson catalogue[NB_BOISSONS])
{
    const Boisson depart[NB_BOISSONS] = {
        {"Cappuccino", 80, 0},
        {"Expresso", 70, 0},
        {"Chocolat", 120, 0},
        {"The citron", 110, 0},
        {"Potage", 180, 0}
    };
    for (int i = 0; i < NB_BOISSONS; i++)
        catalogue[i] = depart[i];
}

int estDisponible(const Boisson *b)
{
    return b->stock > 0;
}

void afficherMenu(const Boisson catalogue[NB_BOISSONS])
{
    printf("\n--- Boissons ---\n");
    for (int i = 0; i < NB_BOISSONS; i++) {
        if (estDisponible(&catalogue[i]))
            printf("%d. %s : %d.%02d euro\n", i + 1, catalogue[i].nom,
                   catalogue[i].prix / 100, catalogue[i].prix % 100);
    }
}

void approvisionner(Boisson *b, int quantite)
{
    if (quantite > 0)
        b->stock += quantite;
}

void servir(Boisson *b)
{
    if (estDisponible(b))
        b->stock--;
}
