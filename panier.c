
#include <stdio.h>
#include <stdlib.h>
#include "panier.h"

// Initialiser le panier
void initialiserPanier(Panier *p)
{
    p->lignes = NULL;
    p->nombreLignes = 0;
    p->montantTotal = 0;
}

// Ajouter un produit au panier
int ajouterAuPanier(Panier *p, Produit produits[],
                    int nbProduits, int idProduit, int quantite)
{
    int i;
    int position = -1;

    // Vérifier la quantité demandée
    if (quantite <= 0)
    {
        printf("Erreur : la quantite doit etre positive.\n");
        return 0;
    }

    // Rechercher le produit dans la liste des produits
    for (i = 0; i < nbProduits; i++)
    {
        if (produits[i].id == idProduit)
        {
            position = i;
            break;
        }
    }

    // Vérifier si le produit existe
    if (position == -1)
    {
        printf("Erreur : produit introuvable.\n");
        return 0;
    }

    // Vérifier la disponibilité du stock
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
// Modifier la quantite d'un produit dans le panier
int modifierQuantite(Panier *p, int idProduit, int nouvelleQuantite)
{
    int i;

    if (nouvelleQuantite <= 0)
    {
        printf("Erreur : la quantite doit etre positive.\n");
        return 0;
    }

    for (i = 0; i < p->nombreLignes; i++)
    {
        if (p->lignes[i].idProduit == idProduit)
        {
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
            // Decaler les elements vers la gauche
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
// Calculer le montant total du panier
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
// Afficher le contenu du panier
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