#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "fichier.h"

/* =========================================================
   SAUVEGARDE DES CATEGORIES ET DES PRODUITS
   ========================================================= */

int sauvegarderDonnees(const Catalogue *c,
                       const ListeCategories *lc)
{
    FILE *fCategories;
    FILE *fProduits;
    int i;
    int erreur = 0;

    /* Ouvrir le fichier des categories */
    fCategories = fopen("categories.txt", "w");

    if (fCategories == NULL) {
        printf("Erreur lors de l'ouverture de categories.txt.\n");
        return 0;
    }

    /* Ouvrir le fichier des produits */
    fProduits = fopen("produits.txt", "w");

    if (fProduits == NULL) {
        printf("Erreur lors de l'ouverture de produits.txt.\n");
        fclose(fCategories);
        return 0;
    }

    /* Sauvegarder les categories */
    for (i = 0; i < lc->nb; i++) {
        if (fprintf(fCategories, "%d|%s\n",
                    lc->tab[i].idCategorie,
                    lc->tab[i].nomCategorie) < 0) {
            erreur = 1;
            break;
        }
    }

    /* Sauvegarder les produits */
    for (i = 0; i < c->nb && !erreur; i++) {
        if (fprintf(fProduits, "%d|%s|%d|%.2f|%d|%d\n",
                    c->tab[i].id,
                    c->tab[i].nom,
                    c->tab[i].categorie,
                    c->tab[i].prix,
                    c->tab[i].quantite,
                    c->tab[i].seuilAlerte) < 0) {
            erreur = 1;
        }
    }

    if (fclose(fCategories) != 0)
        erreur = 1;

    if (fclose(fProduits) != 0)
        erreur = 1;

    if (erreur) {
        printf("Erreur pendant la sauvegarde des donnees.\n");
        return 0;
    }

    printf("Donnees sauvegardees avec succes.\n");
    return 1;
}

/* =========================================================
   CHARGEMENT DES CATEGORIES ET DES PRODUITS
   ========================================================= */

int chargerDonnees(Catalogue *c,
                   ListeCategories *lc)
{
    FILE *fCategories;
    FILE *fProduits;
    char ligne[256];
    int id;
    int categorie;
    int quantite;
    int seuil;
    float prix;
    Categorie cat;
    Produit p;
    int nbCategoriesChargees = 0;
    int nbProduitsCharges = 0;

    /* Charger d'abord les categories */
    errno = 0;
    fCategories = fopen("categories.txt", "r");

    if (fCategories == NULL) {
        if (errno != ENOENT) {
            printf("Erreur lors de l'ouverture de categories.txt.\n");
            return 0;
        }
    } else {
        while (fgets(ligne, sizeof(ligne), fCategories) != NULL) {

            if (sscanf(ligne, "%d|%49[^\n]",
                       &id, cat.nomCategorie) == 2) {

                cat.idCategorie = id;

                if (id > 0 &&
                    rechercherCategorieParId(lc, id) == -1) {

                    if (!ajouterCategorieStruct(lc, cat)) {
                        fclose(fCategories);
                        return 0;
                    }

                    nbCategoriesChargees++;
                }
            }
        }

        fclose(fCategories);
    }

    /* Charger ensuite les produits */
    errno = 0;
    fProduits = fopen("produits.txt", "r");

    if (fProduits == NULL) {
        if (errno != ENOENT) {
            printf("Erreur lors de l'ouverture de produits.txt.\n");
            return 0;
        }
    } else {
        while (fgets(ligne, sizeof(ligne), fProduits) != NULL) {

            if (sscanf(ligne, "%d|%49[^|]|%d|%f|%d|%d",
                       &p.id,
                       p.nom,
                       &categorie,
                       &prix,
                       &quantite,
                       &seuil) == 6) {

                p.categorie = categorie;
                p.prix = prix;
                p.quantite = quantite;
                p.seuilAlerte = seuil;

                if (p.id > 0 &&
                    p.prix > 0 &&
                    p.quantite >= 0 &&
                    p.seuilAlerte >= 0 &&
                    rechercherProduitParId(c, p.id) == -1 &&
                    rechercherCategorieParId(lc, p.categorie) != -1) {

                    if (!ajouterProduitStruct(c, p)) {
                        fclose(fProduits);
                        return 0;
                    }

                    nbProduitsCharges++;
                }
            }
        }

        fclose(fProduits);
    }

    printf("\nChargement termine.\n");
    printf("Categories chargees : %d\n", nbCategoriesChargees);
    printf("Produits charges : %d\n", nbProduitsCharges);

    return 1;
}