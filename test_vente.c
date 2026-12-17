
#include <stdio.h>
#include "vente.h"

int main()
{
    Produit produits[3] = {
        {1, "Souris", "Informatique", 25.0, 10, 2},
        {2, "Clavier", "Informatique", 45.0, 5, 1},
        {3, "Casque", "Accessoires", 60.0, 8, 2}
    };

    Panier p;

    initialiserPanier(&p);

    printf("\n========== TEST DES VENTES ==========\n");

    // Ajouter des produits au panier
    ajouterAuPanier(&p, produits, 3, 1, 2);
    ajouterAuPanier(&p, produits, 3, 2, 1);

    afficherPanier(&p);

    // Confirmer l'achat
    printf("\n--- CONFIRMATION DE L'ACHAT ---\n");

    confirmerAchat(&p, produits, 3, 1);

    // Afficher le stock apres l'achat
    printf("\n--- STOCK APRES ACHAT ---\n");

    printf("Souris : %d\n", produits[0].quantite);
    printf("Clavier : %d\n", produits[1].quantite);

    // Tester un nouvel achat avec annulation
    printf("\n--- TEST ANNULATION ---\n");

    ajouterAuPanier(&p, produits, 3, 1, 2);

    confirmerAchat(&p, produits, 3, 2);

    printf("\nStock souris apres annulation : %d\n",
           produits[0].quantite);

    printf("\n========== FIN DU TEST ==========\n");

    return 0;
}
