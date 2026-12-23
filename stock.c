
#include <stdio.h>
#include <limits.h>
#include "stock.h"

/* Afficher tout le stock */
void afficherStock(const Catalogue *c,
                   const ListeCategories *lc)
{
    int i;

    if (c->nb == 0)
    {
        printf("Aucun produit dans le catalogue.\n");
        return;
    }

    printf("\n========== ETAT DU STOCK ==========\n");

    for (i = 0; i < c->nb; i++)
    {
        printf("\nID : %d\n", c->tab[i].id);
        printf("Nom : %s\n", c->tab[i].nom);
        printf("Categorie : %s\n",
               nomCategorie(lc, c->tab[i].categorie));
        printf("Prix : %.2f\n", c->tab[i].prix);
        printf("Quantite en stock : %d\n",
               c->tab[i].quantite);
        printf("Seuil d'alerte : %d\n",
               c->tab[i].seuilAlerte);
    }
}

/* Approvisionner un produit */
void approvisionnerStock(Catalogue *c)
{
    int id, quantite, indice;

    if (c->nb == 0)
    {
        printf("Aucun produit disponible.\n");
        return;
    }

    id = lireEntier("Donner l'ID du produit : ");

    indice = rechercherProduitParId(c, id);

    if (indice == -1)
    {
        printf("Produit introuvable.\n");
        return;
    }

    quantite = lireEntier("Quantite a ajouter : ");

    if (quantite <= 0)
    {
        printf("La quantite doit etre positive.\n");
        return;
    }

    /* Eviter le depassement de la capacite d'un int */
    if (quantite > INT_MAX - c->tab[indice].quantite)
    {
        printf("Quantite trop importante.\n");
        return;
    }

    c->tab[indice].quantite += quantite;

    printf("\nApprovisionnement effectue avec succes.\n");
    printf("Nouvelle quantite : %d\n",
           c->tab[indice].quantite);
}

/* Afficher les stocks faibles */
void afficherStockFaible(const Catalogue *c,
                         const ListeCategories *lc)
{
    int i;
    int trouve = 0;

    for (i = 0; i < c->nb; i++)
    {
        if (c->tab[i].quantite > 0 &&
            c->tab[i].quantite <= c->tab[i].seuilAlerte)
        {
            printf("\nID : %d\n", c->tab[i].id);
            printf("Nom : %s\n", c->tab[i].nom);
            printf("Categorie : %s\n",
                   nomCategorie(lc, c->tab[i].categorie));
            printf("Quantite restante : %d\n",
                   c->tab[i].quantite);

            trouve = 1;
        }
    }

    if (trouve == 0)
    {
        printf("Aucun produit avec un stock faible.\n");
    }
}

/* Afficher les ruptures de stock */
void afficherRupturesStock(const Catalogue *c,
                           const ListeCategories *lc)
{
    int i;
    int trouve = 0;

    for (i = 0; i < c->nb; i++)
    {
        if (c->tab[i].quantite == 0)
        {
            printf("\nID : %d\n", c->tab[i].id);
            printf("Nom : %s\n", c->tab[i].nom);
            printf("Categorie : %s\n",
                   nomCategorie(lc, c->tab[i].categorie));
            printf("Rupture de stock !\n");

            trouve = 1;
        }
    }

    if (trouve == 0)
    {
        printf("Aucun produit en rupture de stock.\n");
    }
}

/* Menu de gestion du stock */
void menuStock(Catalogue *c, const ListeCategories *lc)
{
    int choix;

    do
    {
        printf("\n========== GESTION DU STOCK ==========\n");
        printf("1. Afficher tout le stock\n");
        printf("2. Approvisionner un produit\n");
        printf("3. Afficher les stocks faibles\n");
        printf("4. Afficher les ruptures de stock\n");
        printf("0. Retour\n");

        choix = lireEntier("Votre choix : ");

        switch (choix)
        {
            case 1:
                afficherStock(c, lc);
                break;

            case 2:
                approvisionnerStock(c);
                break;

            case 3:
                afficherStockFaible(c, lc);
                break;

            case 4:
                afficherRupturesStock(c, lc);
                break;

            case 0:
                printf("Retour au menu administrateur.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}
