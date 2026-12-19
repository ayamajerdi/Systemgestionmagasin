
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

    ajouterAuPanier(&p, produits, 3, 1, 2);
    ajouterAuPanier(&p, produits, 3, 2, 1);

    printf("\n--- AVANT ACHAT ---\n");
    afficherPanier(&p);

    printf("\n--- CONFIRMATION ACHAT ---\n");
    confirmerAchat(&p, produits, 3, 1);

    printf("\n--- STOCK APRES ACHAT ---\n");
    printf("Souris : %d\n", produits[0].quantite);
    printf("Clavier : %d\n", produits[1].quantite);

    return 0;
}
