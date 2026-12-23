#include <stdio.h>
#include "statistiques.h"

/* 1. Nombre total de produits differents */
void afficherNombreProduits(const Catalogue *c)
{
    printf("\nNombre total de produits : %d\n", c->nb);
}

/* 2. Quantite totale de tous les produits */
void afficherQuantiteTotale(const Catalogue *c)
{
    int i;
    int total = 0;

    for (i = 0; i < c->nb; i++) {
        total += c->tab[i].quantite;
    }

    printf("\nQuantite totale en stock : %d\n", total);
}

/* 3. Valeur financiere totale du stock */
void afficherValeurStock(const Catalogue *c)
{
    int i;
    float total = 0;

    for (i = 0; i < c->nb; i++) {
        total += c->tab[i].prix * c->tab[i].quantite;
    }

    printf("\nValeur totale du stock : %.2f\n", total);
}

/* 4. Nombre de produits ayant un stock faible */
void afficherNombreStocksFaibles(const Catalogue *c)
{
    int i;
    int total = 0;

    for (i = 0; i < c->nb; i++) {
        if (c->tab[i].quantite > 0 &&
            c->tab[i].quantite <= c->tab[i].seuilAlerte) {
            total++;
        }
    }

    printf("\nNombre de produits avec un stock faible : %d\n", total);
}

/* 5. Nombre de produits en rupture de stock */
void afficherNombreRuptures(const Catalogue *c)
{
    int i;
    int total = 0;

    for (i = 0; i < c->nb; i++) {
        if (c->tab[i].quantite == 0) {
            total++;
        }
    }

    printf("\nNombre de produits en rupture de stock : %d\n", total);
}

/* Menu principal des statistiques */
void menuStatistiques(const Catalogue *c)
{
    int choix;

    do {
        printf("\n========== STATISTIQUES ==========\n");
        printf("1. Nombre total de produits\n");
        printf("2. Quantite totale en stock\n");
        printf("3. Valeur totale du stock\n");
        printf("4. Nombre de produits avec un stock faible\n");
        printf("5. Nombre de produits en rupture de stock\n");
        printf("0. Retour\n");

        choix = lireEntier("Votre choix : ");

        switch (choix) {
        case 1:
            afficherNombreProduits(c);
            break;

        case 2:
            afficherQuantiteTotale(c);
            break;

        case 3:
            afficherValeurStock(c);
            break;

        case 4:
            afficherNombreStocksFaibles(c);
            break;

        case 5:
            afficherNombreRuptures(c);
            break;

        case 0:
            break;

        default:
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}