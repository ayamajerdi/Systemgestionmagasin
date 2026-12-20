#include <stdio.h>
#include "produit.h"
#include "categorie.h"
#include "panier.h"
#include "vente.h"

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



void menuClient(Catalogue *catalogue, ListeCategories *categories)
{
    Panier panier;
    int choix;

    initialiserPanier(&panier);

    do
    {
        printf("\n========== ESPACE CLIENT ==========\n");
        printf("1. Afficher les produits\n");
        printf("2. Ajouter un produit au panier\n");
        printf("3. Afficher mon panier\n");
        printf("4. Modifier la quantite\n");
        printf("5. Supprimer un produit du panier\n");
        printf("6. Confirmer l'achat\n");
        printf("7. Vider le panier\n");
        printf("0. Retour au menu principal\n");
        printf("===================================\n");

        choix = lireEntier("Votre choix : ");

        switch (choix)
        {
           
            case 1:
                afficherProduits(catalogue, categories);
                break;

            
            case 2:
            {
                int idProduit;
                int quantite;

                if (catalogue->nb == 0)
                {
                    printf("Aucun produit disponible.\n");
                    break;
                }

                afficherProduits(catalogue, categories);

                idProduit = lireEntier("ID du produit : ");
                quantite = lireEntier("Quantite souhaitee : ");

                ajouterAuPanier(&panier, catalogue->tab,
                                catalogue->nb, idProduit, quantite);
                break;
            }

            case 3:
                afficherPanier(&panier);
                break;

            
            case 4:
            {
                int idProduit;
                int nouvelleQuantite;

                if (panier.nombreLignes == 0)
                {
                    printf("Votre panier est vide.\n");
                    break;
                }

                afficherPanier(&panier);

                idProduit = lireEntier("ID du produit a modifier : ");
                nouvelleQuantite = lireEntier("Nouvelle quantite : ");

                modifierQuantite(&panier, catalogue->tab,
                                 catalogue->nb, idProduit,
                                 nouvelleQuantite);
                break;
            }

        
            case 5:
            {
                int idProduit;

                if (panier.nombreLignes == 0)
                {
                    printf("Votre panier est vide.\n");
                    break;
                }

                afficherPanier(&panier);

                idProduit = lireEntier("ID du produit a supprimer : ");

                supprimerDuPanier(&panier, idProduit);
                break;
            }

         
            case 6:
            {
                static int prochainIdVente = 1;

                if (confirmerAchat(&panier, catalogue->tab,
                                   catalogue->nb, prochainIdVente))
                {
                    prochainIdVente++;
                }

                break;
            }


            case 7:
                if (panier.nombreLignes > 0)
                    viderPanier(&panier);
                else
                    printf("Votre panier est deja vide.\n");
                break;

    
            case 0:
                if (panier.nombreLignes > 0)
                {
                    printf("Attention : votre panier contient encore des produits.\n");
                    printf("Le panier sera vide en quittant cet espace.\n");
                    viderPanier(&panier);
                }

                printf("Retour au menu principal.\n");
                break;

            default:
                printf("Choix invalide.\n");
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
        case 2: menuClient(&catalogue, &categories);  break;
        case 0: printf("Au revoir.\n"); break;
        default: printf("Choix invalide.\n");
        }
    } while (choix != 0);

    /* Plus tard : sauvegarderDonnees(...) de fichier.c ici */

    libererCatalogue(&catalogue);
    libererCategories(&categories);
    return 0;
}
