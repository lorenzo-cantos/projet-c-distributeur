#include <stdio.h>
#include "interface.h"

int main(void)
{
    Caisse caisse = {{0}};
    Boisson catalogue[NB_BOISSONS];
    Stats stats = {{{0}}, 0};
    int code;
    int arret = 0;

    initCatalogue(catalogue);
    demarrer(&caisse, catalogue, &code);

    while (!arret) {
        afficherMenu(catalogue);
        printf("8. Etat de la caisse\n9. Menu proprietaire\n");
        int choix = saisirEntier("Votre choix : ", 1, 9);

        if (choix <= NB_BOISSONS)
            vendre(&caisse, catalogue, &stats, choix - 1);
        else if (choix == 8 && verifierCode(code))
            afficherCaisse(&caisse);
        else if (choix == 9 && verifierCode(code))
            arret = menuProprietaire(&caisse, catalogue, &stats);
        else if (choix == 6 || choix == 7)
            printf("Choix inconnu.\n");
    }
    return 0;
}
