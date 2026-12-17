
#include <stdio.h>
#include "panier.h"

int main()
{
    Produit produits[3] = {
        {1, "Souris", "Informatique", 25.0, 10, 2},
        {2, "Clavier", "Informatique", 45.0, 5, 1},
        {3, "Casque", "Accessoires", 60.0, 8, 2}
    };

    Panier p;

    initialiserPanier(&p);

    printf("\n--- TEST AJOUT ---\n");
    ajouterAuPanier(&p, produits, 3, 1, 2);
    ajouterAuPanier(&p, produits, 3, 2, 1);

    printf("\n--- TEST AFFICHAGE ---\n");
    afficherPanier(&p);

    printf("\n--- TEST MODIFICATION ---\n");
    modifierQuantite(&p, 1, 3);
    afficherPanier(&p);

    printf("\n--- TEST SUPPRESSION ---\n");
    supprimerDuPanier(&p, 2);
    afficherPanier(&p);

    printf("\n--- TEST TOTAL ---\n");
    printf("Total : %.2f DT\n", calculerTotal(&p));

    printf("\n--- TEST VIDAGE ---\n");
    viderPanier(&p);

    return 0;
}
