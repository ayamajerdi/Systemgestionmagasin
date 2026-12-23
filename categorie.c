
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "categorie.h"
#include "produit.h"

/* =====================================================================
   TABLEAU DYNAMIQUE DE CATEGORIES
   ===================================================================== */

int initCategories(ListeCategories *lc)
{
    lc->nb = 0;
    lc->capacite = 4;

    lc->tab = malloc(lc->capacite * sizeof(Categorie));

    if (lc->tab == NULL)
    {
        lc->capacite = 0;
        printf("Erreur : memoire insuffisante.\n");
        return 0;
    }

    return 1;
}

void libererCategories(ListeCategories *lc)
{
    free(lc->tab);

    lc->tab = NULL;
    lc->nb = 0;
    lc->capacite = 0;
}

int rechercherCategorieParId(const ListeCategories *lc, int id)
{
    int i;

    for (i = 0; i < lc->nb; i++)
    {
        if (lc->tab[i].idCategorie == id)
            return i;
    }

    return -1;
}

const char *nomCategorie(const ListeCategories *lc, int id)
{
    int i = rechercherCategorieParId(lc, id);

    if (i == -1)
        return "?";

    return lc->tab[i].nomCategorie;
}

/* Retourne 1 si le nom existe deja */
static int nomExiste(const ListeCategories *lc, const char *nom)
{
    int i;

    for (i = 0; i < lc->nb; i++)
    {
        if (comparerSansCasse(lc->tab[i].nomCategorie, nom) == 0)
            return 1;
    }

    return 0;
}

/* =====================================================================
   AJOUT D'UNE CATEGORIE DANS LE TABLEAU
   ===================================================================== */

int ajouterCategorieStruct(ListeCategories *lc, Categorie c)
{
    if (lc->nb == lc->capacite)
    {
        int nouvelleCapacite =
            (lc->capacite == 0) ? 4 : lc->capacite * 2;

        Categorie *nouveau = realloc(
            lc->tab,
            nouvelleCapacite * sizeof(Categorie)
        );

        if (nouveau == NULL)
        {
            printf("Erreur : memoire insuffisante (realloc).\n");
            return 0;
        }

        lc->tab = nouveau;
        lc->capacite = nouvelleCapacite;
    }

    lc->tab[lc->nb] = c;
    lc->nb++;

    return 1;
}

/* =====================================================================
   AJOUT D'UNE CATEGORIE
   ===================================================================== */

void ajouterCategorie(ListeCategories *lc)
{
    Categorie c;

    printf("\n--- Ajouter une categorie ---\n");

    while (1)
    {
        c.idCategorie = lireEntier("Identifiant : ");

        if (c.idCategorie <= 0)
        {
            printf("Erreur : l'identifiant doit etre positif.\n");
        }
        else if (rechercherCategorieParId(lc, c.idCategorie) != -1)
        {
            printf("Erreur : cet identifiant existe deja.\n");
        }
        else
        {
            break;
        }
    }

    while (1)
    {
        lireChaine("Nom de la categorie : ",
                   c.nomCategorie,
                   TAILLE_NOM);

        if (nomExiste(lc, c.nomCategorie))
        {
            printf("Erreur : cette categorie existe deja.\n");
        }
        else
        {
            break;
        }
    }

    if (ajouterCategorieStruct(lc, c))
    {
        printf("\nCategorie ajoutee avec succes.\n");

        /* Verification */
        printf("DEBUG : nombre de categories = %d\n", lc->nb);
        printf("DEBUG : derniere categorie = %s\n",
               lc->tab[lc->nb - 1].nomCategorie);
    }
    else
    {
        printf("Erreur lors de l'ajout de la categorie.\n");
    }
}

/* =====================================================================
   AFFICHER LES CATEGORIES
   ===================================================================== */

void afficherCategories(const ListeCategories *lc)
{
    int i;

    if (lc->nb == 0)
    {
        printf("\nAucune categorie.\n");
        return;
    }

    printf("\n%-5s %s\n", "ID", "Categorie");
    printf("-----------------------------\n");

    for (i = 0; i < lc->nb; i++)
    {
        printf("%-5d %s\n",
               lc->tab[i].idCategorie,
               lc->tab[i].nomCategorie);
    }
}

/* =====================================================================
   MODIFIER UNE CATEGORIE
   ===================================================================== */

void modifierCategorie(ListeCategories *lc)
{
    int id, i;
    char nouveau[TAILLE_NOM];

    printf("\n--- Modifier une categorie ---\n");

    id = lireEntier("Identifiant de la categorie : ");

    i = rechercherCategorieParId(lc, id);

    if (i == -1)
    {
        printf("Categorie introuvable.\n");
        return;
    }

    lireChaine("Nouveau nom : ", nouveau, TAILLE_NOM);

    if (nomExiste(lc, nouveau) &&
        comparerSansCasse(lc->tab[i].nomCategorie, nouveau) != 0)
    {
        printf("Erreur : ce nom existe deja.\n");
        return;
    }

    strcpy(lc->tab[i].nomCategorie, nouveau);

    printf("Categorie modifiee avec succes.\n");
}

/* =====================================================================
   SUPPRIMER UNE CATEGORIE
   ===================================================================== */

void supprimerCategorie(ListeCategories *lc,
                        const struct Catalogue *cat)
{
    int id, i, j;

    printf("\n--- Supprimer une categorie ---\n");

    id = lireEntier("Identifiant de la categorie : ");

    i = rechercherCategorieParId(lc, id);

    if (i == -1)
    {
        printf("Categorie introuvable.\n");
        return;
    }

    if (categorieUtilisee(cat, id))
    {
        printf("Suppression refusee : des produits utilisent cette categorie.\n");
        return;
    }

    for (j = i; j < lc->nb - 1; j++)
    {
        lc->tab[j] = lc->tab[j + 1];
    }

    lc->nb--;

    printf("Categorie supprimee avec succes.\n");
}

/* =====================================================================
   MENU DES CATEGORIES
   ===================================================================== */

void menuCategories(ListeCategories *lc,
                    struct Catalogue *cat)
{
    int choix;

    do
    {
        printf("\n===== GESTION DES CATEGORIES =====\n");
        printf("1. Ajouter une categorie\n");
        printf("2. Afficher les categories\n");
        printf("3. Modifier une categorie\n");
        printf("4. Supprimer une categorie\n");
        printf("0. Retour\n");

        choix = lireEntier("Votre choix : ");

        switch (choix)
        {
            case 1:
                ajouterCategorie(lc);
                break;

            case 2:
                afficherCategories(lc);
                break;

            case 3:
                modifierCategorie(lc);
                break;

            case 4:
                supprimerCategorie(lc, cat);
                break;

            case 0:
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}
