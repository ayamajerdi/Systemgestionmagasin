
#include <stdio.h>
#include <stdlib.h>
#include "panier.h"

void initialiserPanier(Panier *p)
{
    p->lignes = NULL;
    p->nombreLignes = 0;
    p->montantTotal = 0;
}

int ajouterAuPanier(Panier *p, Produit produits[],
                    int nbProduits, int idProduit, int quantite)
{
    int i;
    int position = -1;

    if (quantite <= 0)
    {
        printf("Erreur : la quantite doit etre positive.\n");
        return 0;
    }

    for (i = 0; i < nbProduits; i++)
    {
        if (produits[i].id == idProduit)
        {
            position = i;
            break;
        }
    }

    if (position == -1)
    {
        printf("Erreur : produit introuvable.\n");
        return 0;
    }


    if (quantite > produits[position].quantite)
    {
        printf("Erreur : stock insuffisant.\n");
        return 0;
    }

    // Vérifier si le produit existe déjà dans le panier
    for (i = 0; i < p->nombreLignes; i++)
    {
        if (p->lignes[i].idProduit == idProduit)
        {
            if (p->lignes[i].quantite + quantite >
                produits[position].quantite)
            {
                printf("Erreur : stock insuffisant.\n");
                return 0;
            }

            p->lignes[i].quantite += quantite;
            p->montantTotal += quantite * p->lignes[i].prixUnitaire;

            printf("Quantite du produit mise a jour.\n");
            return 1;
        }
    }

    // Agrandir le tableau dynamique
    LignePanier *temp = realloc(
        p->lignes,
        (p->nombreLignes + 1) * sizeof(LignePanier)
    );

    if (temp == NULL)
    {
        printf("Erreur d'allocation memoire.\n");
        return 0;
    }

    p->lignes = temp;

    // Ajouter le nouveau produit
    p->lignes[p->nombreLignes].idProduit = idProduit;
    p->lignes[p->nombreLignes].quantite = quantite;
    p->lignes[p->nombreLignes].prixUnitaire =
        produits[position].prix;

    p->montantTotal += quantite * produits[position].prix;

    p->nombreLignes++;

    printf("Produit ajoute au panier avec succes.\n");

    return 1;
}

int modifierQuantite(Panier *p, Produit produits[],
                     int nbProduits, int idProduit,
                     int nouvelleQuantite)
{
    int i, j;
    int position = -1;

    if (nouvelleQuantite <= 0) {
        printf("Erreur : la quantite doit etre positive.\n");
        return 0;
    }

    /* Rechercher le produit dans le catalogue */
    for (j = 0; j < nbProduits; j++) {
        if (produits[j].id == idProduit) {
            position = j;
            break;
        }
    }

    if (position == -1) {
        printf("Produit introuvable dans le catalogue.\n");
        return 0;
    }

    /* Verifier le stock disponible */
    if (nouvelleQuantite > produits[position].quantite) {
        printf("Erreur : stock insuffisant. Stock disponible : %d\n",
               produits[position].quantite);
        return 0;
    }

    /* Modifier la quantite dans le panier */
    for (i = 0; i < p->nombreLignes; i++) {
        if (p->lignes[i].idProduit == idProduit) {
            p->lignes[i].quantite = nouvelleQuantite;
            p->montantTotal = calculerTotal(p);

            printf("Quantite modifiee avec succes.\n");
            return 1;
        }
    }

    printf("Produit introuvable dans le panier.\n");
    return 0;
}

// Supprimer un produit du panier
int supprimerDuPanier(Panier *p, int idProduit)
{
    int i, j;

    for (i = 0; i < p->nombreLignes; i++)
    {
        if (p->lignes[i].idProduit == idProduit)
        {
            // Decaler des element 
            for (j = i; j < p->nombreLignes - 1; j++)
            {
                p->lignes[j] = p->lignes[j + 1];
            }

            p->nombreLignes--;

            if (p->nombreLignes == 0)
            {
                free(p->lignes);
                p->lignes = NULL;
            }
            else
            {
                LignePanier *temp = realloc(
                    p->lignes,
                    p->nombreLignes * sizeof(LignePanier)
                );

                if (temp != NULL)
                    p->lignes = temp;
            }

            p->montantTotal = calculerTotal(p);

            printf("Produit supprime du panier.\n");
            return 1;
        }
    }

    printf("Produit introuvable dans le panier.\n");
    return 0;
}
float calculerTotal(Panier *p)
{
    int i;
    float total = 0;

    for (i = 0; i < p->nombreLignes; i++)
    {
        total += p->lignes[i].quantite *
                 p->lignes[i].prixUnitaire;
    }

    return total;
}
void afficherPanier(Panier *p)
{
    int i;

    if (p->nombreLignes == 0)
    {
        printf("\nVotre panier est vide.\n");
        return;
    }

    printf("\n========== MON PANIER ==========\n");

    printf("ID\tQuantite\tPrix\tSous-total\n");

    for (i = 0; i < p->nombreLignes; i++)
    {
        printf("%d\t%d\t\t%.2f DT\t%.2f DT\n",
               p->lignes[i].idProduit,
               p->lignes[i].quantite,
               p->lignes[i].prixUnitaire,
               p->lignes[i].quantite *
               p->lignes[i].prixUnitaire);
    }

    p->montantTotal = calculerTotal(p);

    printf("--------------------------------\n");
    printf("TOTAL : %.2f DT\n", p->montantTotal);
    printf("================================\n");
}
void viderPanier(Panier *p)
{
    free(p->lignes);

    p->lignes = NULL;
    p->nombreLignes = 0;
    p->montantTotal = 0;

    printf("Panier vide avec succes.\n");
}