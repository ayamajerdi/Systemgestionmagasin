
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

// Initialiser le panier
void initialiserPanier(Panier *p);

// Ajouter un produit
int ajouterAuPanier(Panier *p, Produit produits[],
                    int nbProduits, int idProduit, int quantite);

// Modifier la quantité
int modifierQuantite(Panier *p, int idProduit, int nouvelleQuantite);

// Supprimer un produit
int supprimerDuPanier(Panier *p, int idProduit);

// Afficher le panier
void afficherPanier(Panier *p);

// Calculer le montant 
float calculerTotal(Panier *p);

// Vider  le panier
void viderPanier(Panier *p);

#endif
