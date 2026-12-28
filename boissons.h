/* Module Boissons : catalogue, prix (en centimes) et stocks. */
#ifndef BOISSONS_H
#define BOISSONS_H

#define NB_BOISSONS 5

typedef struct {
    const char *nom;
    int prix;
    int stock;
} Boisson;

void initCatalogue(Boisson catalogue[NB_BOISSONS]);
void afficherMenu(const Boisson catalogue[NB_BOISSONS]);
int estDisponible(const Boisson *b);
void approvisionner(Boisson *b, int quantite);
void servir(Boisson *b);

#endif
