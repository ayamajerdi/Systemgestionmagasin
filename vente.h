
#ifndef VENTE_H
#define VENTE_H

#include "panier.h"
#include "produit.h"

typedef struct {
    int idVente;
    char date[20];
    LignePanier *lignes;
    int nombreLignes;
    float montantTotal;
} Vente;

/* Confirmer un achat */
int confirmerAchat(Panier *p, Produit produits[],
                   int nbProduits, int idVente);

/* Afficher le ticket */
void afficherTicket(Vente *v);

/* Liberer la memoire d'une vente */
void libererVente(Vente *v);

/* Enregistrer une vente dans le fichier */
int enregistrerVente(const Vente *v);

/* Afficher l'historique des ventes */
void afficherHistorique(void);

#endif
