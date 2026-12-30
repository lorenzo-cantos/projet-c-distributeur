# Fiche module Interface

Responsable : Lorenzo Cantos

**Fichiers :** interface.h, interface.c, main.c

**Rôle :** saisies, menus, vente et boucle principale.

**Données :** utilise les trois autres modules, sans variable globale.

**Fonctions :**
- saisirEntier : redemande tant que la saisie est invalide
- verifierCode : contrôle le code propriétaire
- demarrer : caisse, stocks et code
- vendre : paiement, rendu ou remboursement, service
- menuProprietaire : approvisionner, clôturer, arrêter

**Limite :** affiche le montant remboursé, pas le détail des pièces.
