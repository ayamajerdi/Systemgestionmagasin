
#ifndef STOCK_H
#define STOCK_H

#include "produit.h"

/* Afficher tout le stock */
void afficherStock(const Catalogue *c,
                   const ListeCategories *lc);

/* Approvisionner un produit */
void approvisionnerStock(Catalogue *c);

/* Afficher les produits avec un stock faible */
void afficherStockFaible(const Catalogue *c,
                         const ListeCategories *lc);

/* Afficher les produits en rupture */
void afficherRupturesStock(const Catalogue *c,
                           const ListeCategories *lc);

/* Menu de gestion du stock */
void menuStock(Catalogue *c, const ListeCategories *lc);

#endif
