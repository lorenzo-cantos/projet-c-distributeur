/* Module Statistiques : ventes par jour et par boisson. */
#ifndef STATS_H
#define STATS_H

#include "boissons.h"

#define NB_JOURS 7

typedef struct {
    int ventes[NB_JOURS][NB_BOISSONS];
    int jour; /* jour en cours, de 0 a NB_JOURS - 1 */
} Stats;

void enregistrerVente(Stats *s, int boisson);
void bilanJour(const Stats *s, const Boisson catalogue[NB_BOISSONS]);
void bilanSemaine(const Stats *s, const Boisson catalogue[NB_BOISSONS]);
void cloturerJour(Stats *s);

#endif
