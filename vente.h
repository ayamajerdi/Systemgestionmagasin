
#ifndef VENTE_H
#define VENTE_H

#include "panier.h"
#include "produit.h"

typedef struct
{
    int idVente;
    char date[20];
    LignePanier *lignes;
    int nombreLignes;
    float montantTotal;
} Vente;

int confirmerAchat(Panier *p, Produit produits[],
                   int nbProduits, int idVente);

void afficherTicket(Vente *v);

void libererVente(Vente *v);

#endif
