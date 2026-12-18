/* main.c : menu principal du systeme de gestion d'un magasin.
   Partie Administrateur : Maram.
   Les parties marquees (Aya) / (Mariem) seront branchees a l'integration. */

#include <stdio.h>
#include "produit.h"
#include "categorie.h"

static void menuAdministrateur(Catalogue *catalogue, ListeCategories *categories)
{
    int choix;

    do {
        printf("\n===== MENU ADMINISTRATEUR =====\n");
        printf("1. Gestion des produits\n");
        printf("2. Gestion des categories\n");
        printf("3. Gestion des stocks\n");
        printf("4. Historique des ventes\n");
        printf("5. Statistiques\n");
        printf("6. Sauvegarder les donnees\n");
        printf("0. Retour\n");
        choix = lireEntier("Votre choix : ");

        switch (choix) {
        case 1: menuProduits(catalogue, categories);    break;
        case 2: menuCategories(categories, catalogue);  break;
        case 3: printf("Gestion des stocks : a venir (Mariem).\n");       break;
        case 4: printf("Historique des ventes : a venir (Mariem).\n");    break;
        case 5: printf("Statistiques : a venir (Mariem).\n");             break;
        case 6: printf("Sauvegarde : a venir (Mariem, fichier.c).\n");    break;
        case 0: break;
        default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

int main(void)
{
    Catalogue catalogue;
    ListeCategories categories;
    int choix;

    if (!initCatalogue(&catalogue))
        return 1;
    if (!initCategories(&categories)) {
        libererCatalogue(&catalogue);
        return 1;
    }

    /* Plus tard : chargerDonnees(&catalogue, &categories) de fichier.c ici */

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Espace Administrateur\n");
        printf("2. Espace Client\n");
        printf("0. Quitter\n");
        choix = lireEntier("Votre choix : ");

        switch (choix) {
        case 1: menuAdministrateur(&catalogue, &categories); break;
        case 2: printf("Espace Client : a venir (Aya).\n");  break;
        case 0: printf("Au revoir.\n"); break;
        default: printf("Choix invalide.\n");
        }
    } while (choix != 0);

    /* Plus tard : sauvegarderDonnees(...) de fichier.c ici */

    libererCatalogue(&catalogue);
    libererCategories(&categories);
    return 0;
}
