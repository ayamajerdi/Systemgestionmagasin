#ifndef PRODUIT_H
#define PRODUIT_H

#include "categorie.h"

/* Un produit */
typedef struct {
    int   id;
    char  nom[TAILLE_NOM];
    int   categorie;      /* idCategorie */
    float prix;
    int   quantite;
    int   seuilAlerte;
} Produit;

/* Tableau dynamique de produits (le catalogue) */
typedef struct Catalogue {
    Produit *tab;
    int nb;
    int capacite;
} Catalogue;

/* ---------- Outils de saisie / chaines (utilises aussi par les autres modules) ---------- */
int   lireEntier(const char *message);
float lireReel(const char *message);
void  lireChaine(const char *message, char *dest, int taille);
int   comparerSansCasse(const char *a, const char *b);
int   contientSansCasse(const char *texte, const char *motif);

/* ---------- Gestion du catalogue ---------- */
int   initCatalogue(Catalogue *c);
void  libererCatalogue(Catalogue *c);

int   rechercherProduitParId(const Catalogue *c, int id);    /* indice ou -1 */
int   ajouterProduitStruct(Catalogue *c, Produit p);         /* utilise aussi par fichier.c */

void  ajouterProduit(Catalogue *c, const ListeCategories *lc);
void  afficherProduits(const Catalogue *c, const ListeCategories *lc);
void  rechercherProduit(const Catalogue *c, const ListeCategories *lc);
void  modifierProduit(Catalogue *c, const ListeCategories *lc);
void  supprimerProduit(Catalogue *c);
void  trierProduits(Catalogue *c, const ListeCategories *lc);

int   categorieUtilisee(const Catalogue *c, int idCategorie);

void  menuProduits(Catalogue *c, const ListeCategories *lc);

#endif
