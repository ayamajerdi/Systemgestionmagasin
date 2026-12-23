
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "vente.h"


/* Afficher le ticket d'une vente */
void afficherTicket(Vente *v)
{
    int i;

    printf("\n========== TICKET DE VENTE ==========\n");

    printf("Numero de vente : %d\n", v->idVente);
    printf("Date : %s\n", v->date);

    printf("------------------------------------\n");

    for (i = 0; i < v->nombreLignes; i++)
    {
        printf("Produit ID : %d\n", v->lignes[i].idProduit);

        printf("Quantite : %d\n", v->lignes[i].quantite);

        printf("Prix unitaire : %.2f DT\n",
               v->lignes[i].prixUnitaire);

        printf("Sous-total : %.2f DT\n",
               v->lignes[i].quantite *
               v->lignes[i].prixUnitaire);

        printf("------------------------------------\n");
    }

    printf("TOTAL PAYE : %.2f DT\n", v->montantTotal);

    printf("====================================\n");
}


/* Liberer la memoire d'une vente */
void libererVente(Vente *v)
{
    if (v != NULL)
    {
        free(v->lignes);

        v->lignes = NULL;
        v->nombreLignes = 0;
        v->montantTotal = 0;
        v->idVente = 0;
        v->date[0] = '\0';
    }
}


/* Enregistrer une vente dans ventes.txt */
int enregistrerVente(const Vente *v)
{
    FILE *f;
    int i;

    f = fopen("ventes.txt", "a");

    if (f == NULL)
    {
        printf("Erreur : impossible d'ouvrir ventes.txt.\n");
        return 0;
    }

    /* Enregistrer les informations generales */
    if (fprintf(f, "%d|%s|%.2f|%d\n",
                v->idVente,
                v->date,
                v->montantTotal,
                v->nombreLignes) < 0)
    {
        fclose(f);
        return 0;
    }

    /* Enregistrer les details des produits vendus */
    for (i = 0; i < v->nombreLignes; i++)
    {
        if (fprintf(f, "%d|%d|%.2f\n",
                    v->lignes[i].idProduit,
                    v->lignes[i].quantite,
                    v->lignes[i].prixUnitaire) < 0)
        {
            fclose(f);
            return 0;
        }
    }

    if (fclose(f) != 0)
    {
        return 0;
    }

    return 1;
}


/* Afficher toutes les ventes enregistrees */
void afficherHistorique(void)
{
    FILE *f;

    int idVente;
    int nombreLignes;

    int i;
    int idProduit;
    int quantite;

    float montantTotal;
    float prixUnitaire;

    char date[20];

    f = fopen("ventes.txt", "r");

    if (f == NULL)
    {
        printf("\nAucune vente enregistree.\n");
        return;
    }

    printf("\n========== HISTORIQUE DES VENTES ==========\n");

    while (fscanf(f, "%d|%19[^|]|%f|%d",
                  &idVente,
                  date,
                  &montantTotal,
                  &nombreLignes) == 4)
    {
        printf("\nNumero de vente : %d\n", idVente);
        printf("Date : %s\n", date);

        printf("------------------------------------\n");

        for (i = 0; i < nombreLignes; i++)
        {
            if (fscanf(f, "%d|%d|%f",
                       &idProduit,
                       &quantite,
                       &prixUnitaire) != 3)
            {
                printf("Erreur de lecture du fichier.\n");
                fclose(f);
                return;
            }

            printf("Produit ID : %d\n", idProduit);
            printf("Quantite : %d\n", quantite);

            printf("Prix unitaire : %.2f DT\n",
                   prixUnitaire);

            printf("Sous-total : %.2f DT\n",
                   quantite * prixUnitaire);

            printf("------------------------------------\n");
        }

        printf("TOTAL : %.2f DT\n", montantTotal);
        printf("====================================\n");
    }

    fclose(f);
}


/* Confirmer un achat */
int confirmerAchat(Panier *p, Produit produits[],
                   int nbProduits, int idVente)
{
    int i, j;
    char choix;

    Vente v;

    v.idVente = 0;
    v.nombreLignes = 0;
    v.montantTotal = 0;
    v.lignes = NULL;
    v.date[0] = '\0';

    /* Verifier si le panier est vide */
    if (p == NULL || p->nombreLignes == 0)
    {
        printf("Erreur : le panier est vide.\n");
        return 0;
    }

    /* Verifier les produits et le stock */
    for (i = 0; i < p->nombreLignes; i++)
    {
        int trouve = 0;

        for (j = 0; j < nbProduits; j++)
        {
            if (produits[j].id == p->lignes[i].idProduit)
            {
                trouve = 1;

                if (p->lignes[i].quantite <= 0 ||
                    p->lignes[i].quantite > produits[j].quantite)
                {
                    printf("Stock insuffisant pour le produit ID %d.\n",
                           produits[j].id);
                    return 0;
                }

                break;
            }
        }

        if (!trouve)
        {
            printf("Produit ID %d introuvable.\n",
                   p->lignes[i].idProduit);
            return 0;
        }
    }

    /* Preparer les informations de la vente */
    v.idVente = idVente;
    v.nombreLignes = p->nombreLignes;
    v.montantTotal = calculerTotal(p);

    /* Allouer la memoire pour les lignes de vente */
    v.lignes = malloc(v.nombreLignes * sizeof(LignePanier));

    if (v.lignes == NULL)
    {
        printf("Erreur d'allocation memoire.\n");
        return 0;
    }

    /* Copier les lignes du panier */
    memcpy(v.lignes, p->lignes,
           v.nombreLignes * sizeof(LignePanier));

    /* Enregistrer la date */
    time_t maintenant = time(NULL);
    struct tm *dateActuelle = localtime(&maintenant);

    if (dateActuelle != NULL)
    {
        strftime(v.date, sizeof(v.date),
                 "%d/%m/%Y %H:%M", dateActuelle);
    }
    else
    {
        strcpy(v.date, "Date inconnue");
    }

    /* Demander la confirmation */
    printf("\nMontant total : %.2f DT\n", v.montantTotal);
    printf("Confirmer l'achat ? (O/N) : ");

    if (scanf(" %c", &choix) != 1)
    {
        libererVente(&v);
        printf("Erreur de saisie.\n");
        return 0;
    }

    if (choix != 'O' && choix != 'o')
    {
        libererVente(&v);

        printf("Achat annule. Stock inchange.\n");
        return 0;
    }

    /* Paiement */
    printf("\nPaiement en cours...\n");
    printf("Paiement accepte !\n");

    /* Enregistrer la vente dans le fichier */
    if (!enregistrerVente(&v))
    {
        printf("Erreur : vente non enregistree.\n");
        libererVente(&v);
        return 0;
    }

    printf("Vente enregistree avec succes !\n");

    /* Diminuer le stock apres confirmation */
    for (i = 0; i < p->nombreLignes; i++)
    {
        for (j = 0; j < nbProduits; j++)
        {
            if (produits[j].id == p->lignes[i].idProduit)
            {
                produits[j].quantite -= p->lignes[i].quantite;
                break;
            }
        }
    }

    /* Afficher le ticket */
    afficherTicket(&v);

    /* Liberer la memoire et vider le panier */
    libererVente(&v);
    viderPanier(p);

    return 1;
}
