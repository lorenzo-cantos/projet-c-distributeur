# Fiche module Caisse

Responsable : Lorenzo Cantos

**Fichiers :** caisse.h, caisse.c

**Rôle :** gérer les pièces et la monnaie.

**Données :** Caisse : nombre de pièces de chaque valeur (200 à 5 centimes).

**Fonctions :**
- valeurPiece : valeur d'une case
- encaisser : ajoute une pièce si elle est acceptée
- rendre : calcule le rendu, plus grosses pièces d'abord
- retirer : enlève des pièces (remboursement)
- afficherCaisse : contenu et total

**Limite :** le rendu glouton peut échouer alors qu'une solution existe.
