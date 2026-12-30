# Fiche module Statistiques

Responsable : Lorenzo Cantos

**Fichiers :** stats.h, stats.c

**Rôle :** ventes et recettes.

**Données :** Stats : tableau ventes[7][5] et jour en cours.

**Fonctions :**
- enregistrerVente : ajoute 1 à la vente du jour
- bilanJour : ventes et recette du jour
- bilanSemaine : du début de semaine à aujourd'hui
- cloturerJour : jour suivant, remise à zéro après le 7e

**Limite :** les ventes sont perdues à l'arrêt du programme.
