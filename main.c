
#include <stdio.h>

#include "produit.h"
#include "categorie.h"
#include "panier.h"
#include "vente.h"
#include "stock.h"
#include "statistiques.h"
#include "fichier.h"


/* Determiner le prochain identifiant de vente */
int prochainIdVente(void)
{
    FILE *f;
    int id, maxId = 0;
    int nombreLignes;
    float total;
    char date[20];

    f = fopen("ventes.txt", "r");

    if (f == NULL)
        return 1;

    while (fscanf(f, "%d|%19[^|]|%f|%d",
                  &id, date, &total, &nombreLignes) == 4)
    {
        if (id > maxId)
            maxId = id;

        /* Ignorer les details des produits de cette vente */
        for (int i = 0; i < nombreLignes; i++)
        {
            int idProduit, quantite;
            float prix;

            if (fscanf(f, "%d|%d|%f",
                       &idProduit, &quantite, &prix) != 3)
            {
                fclose(f);
                return maxId + 1;
            }
        }
    }

    fclose(f);

    return maxId + 1;
}


/* Menu administrateur */
void menuAdministrateur(Catalogue *catalogue,
                        ListeCategories *categories)
{
    int choix;

    do
    {
        printf("\n========== MENU ADMINISTRATEUR ==========\n");
        printf("1. Gestion des produits\n");
        printf("2. Gestion des categories\n");
        printf("3. Gestion du stock\n");
        printf("4. Historique des ventes\n");
        printf("5. Statistiques\n");
        printf("6. Sauvegarder les donnees\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");

        choix = lireEntier("");

        switch (choix)
        {
            case 1:
                menuProduits(catalogue, categories);
                break;

            case 2:
                menuCategories(categories, catalogue);
                break;

            case 3:
                menuStock(catalogue, categories);
                break;

            case 4:
                afficherHistorique();
                break;

            case 5:
                menuStatistiques(catalogue);
                break;

            case 6:
                if (sauvegarderDonnees(catalogue, categories))
                    printf("\nDonnees sauvegardees avec succes !\n");
                else
                    printf("\nErreur lors de la sauvegarde.\n");
                break;

            case 0:
                printf("\nRetour au menu principal.\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 0);
}


/* Menu client */
void menuClient(Catalogue *catalogue,
                ListeCategories *categories,
                int *idVente)
{
    int choix;
    Panier panier;

    initialiserPanier(&panier);

    do
    {
        printf("\n========== MENU CLIENT ==========\n");
        printf("1. Afficher les produits\n");
        printf("2. Ajouter un produit au panier\n");
        printf("3. Afficher le panier\n");
        printf("4. Modifier la quantite d'un produit\n");
        printf("5. Supprimer un produit du panier\n");
        printf("6. Confirmer l'achat\n");
        printf("7. Vider le panier\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");

        choix = lireEntier("");

        switch (choix)
        {
            case 1:
                afficherProduits(catalogue, categories);
                break;

            case 2:
            {
                int idProduit, quantite;

                idProduit = lireEntier("Identifiant du produit : ");
                quantite = lireEntier("Quantite souhaitee : ");

                if (ajouterAuPanier(&panier,
                                    catalogue->tab,
                                    catalogue->nb,
                                    idProduit,
                                    quantite))
                {
                    printf("\nProduit ajoute au panier.\n");
                }
                else
                {
                    printf("\nImpossible d'ajouter ce produit.\n");
                }

                break;
            }

            case 3:
                afficherPanier(&panier);
                break;

            case 4:
            {
                int idProduit, quantite;

                idProduit = lireEntier("Identifiant du produit : ");
                quantite = lireEntier("Nouvelle quantite : ");

                if (modifierQuantite(&panier,
                                     catalogue->tab,
                                     catalogue->nb,
                                     idProduit,
                                     quantite))
                {
                    printf("\nQuantite modifiee.\n");
                }
                else
                {
                    printf("\nModification impossible.\n");
                }

                break;
            }

            case 5:
            {
                int idProduit;

                idProduit = lireEntier("Identifiant du produit : ");

                if (supprimerDuPanier(&panier, idProduit))
                    printf("\nProduit supprime du panier.\n");
                else
                    printf("\nProduit introuvable dans le panier.\n");

                break;
            }

            case 6:
                if (confirmerAchat(&panier,
                                   catalogue->tab,
                                   catalogue->nb,
                                   *idVente))
                {
                    (*idVente)++;
                }
                break;

            case 7:
                viderPanier(&panier);
                printf("\nPanier vide.\n");
                break;

            case 0:
                printf("\nRetour au menu principal.\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 0);

    viderPanier(&panier);
}


/* Programme principal */
int main()
{
    Catalogue catalogue;
    ListeCategories categories;

    int choix;
    int idVente;

    /* Initialisation */
    if (!initCatalogue(&catalogue))
    {
        printf("Erreur d'initialisation du catalogue.\n");
        return 1;
    }

    if (!initCategories(&categories))
    {
        printf("Erreur d'initialisation des categories.\n");
        libererCatalogue(&catalogue);
        return 1;
    }

    /* Charger les donnees depuis les fichiers */
    if (!chargerDonnees(&catalogue, &categories))
    {
        printf("Erreur lors du chargement des donnees.\n");
        libererCatalogue(&catalogue);
        libererCategories(&categories);
        return 1;
    }

    /* Recuperer le prochain identifiant de vente */
    idVente = prochainIdVente();

    /* Menu principal */
    do
    {
        printf("\n========== GESTION D'UN MAGASIN ==========\n");
        printf("1. Espace administrateur\n");
        printf("2. Espace client\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choix = lireEntier("");

        switch (choix)
        {
            case 1:
                menuAdministrateur(&catalogue, &categories);
                break;

            case 2:
                menuClient(&catalogue, &categories, &idVente);
                break;

            case 0:
                printf("\nFermeture du programme...\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 0);

    /* Sauvegarder automatiquement avant de quitter */
    if (sauvegarderDonnees(&catalogue, &categories))
        printf("Donnees sauvegardees.\n");
    else
        printf("Erreur lors de la sauvegarde.\n");

    /* Liberer la memoire */
    libererCatalogue(&catalogue);
    libererCategories(&categories);

    printf("Au revoir !\n");

    return 0;
}
