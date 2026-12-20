
#ifndef PANIER_H
#define PANIER_H

#include "produit.h"

typedef struct {
    int idProduit;
    int quantite;
    float prixUnitaire;
} LignePanier;

typedef struct {
    LignePanier *lignes;
    int nombreLignes;
    float montantTotal;
} Panier;


void initialiserPanier(Panier *p);


int ajouterAuPanier(Panier *p, Produit produits[],
                    int nbProduits, int idProduit, int quantite);

int modifierQuantite(Panier *p, Produit produits[],
                     int nbProduits, int idProduit,
                     int nouvelleQuantite);


int supprimerDuPanier(Panier *p, int idProduit);


void afficherPanier(Panier *p);


float calculerTotal(Panier *p);


void viderPanier(Panier *p);

#endif
