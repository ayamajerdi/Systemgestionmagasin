
#ifndef FICHIER_H
#define FICHIER_H

#include "produit.h"
#include "categorie.h"

int sauvegarderDonnees(const Catalogue *c,
                       const ListeCategories *lc);

int chargerDonnees(Catalogue *c,
                   ListeCategories *lc);

#endif
