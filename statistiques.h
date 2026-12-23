#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include "produit.h"

void afficherNombreProduits(const Catalogue *c);
void afficherQuantiteTotale(const Catalogue *c);
void afficherValeurStock(const Catalogue *c);
void afficherNombreStocksFaibles(const Catalogue *c);
void afficherNombreRuptures(const Catalogue *c);
void menuStatistiques(const Catalogue *c);

#endif