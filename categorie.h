#ifndef CATEGORIE_H
#define CATEGORIE_H

#define TAILLE_NOM 50

/* Une categorie */
typedef struct {
    int  idCategorie;
    char nomCategorie[TAILLE_NOM];
} Categorie;

/* Tableau dynamique de categories */
typedef struct {
    Categorie *tab;   /* pointeur vers le tableau (malloc / realloc) */
    int nb;           /* nombre de categories actuellement stockees */
    int capacite;     /* taille reservee en memoire */
} ListeCategories;

struct Catalogue;     /* defini dans produit.h */

int         initCategories(ListeCategories *lc);
void        libererCategories(ListeCategories *lc);

int         rechercherCategorieParId(const ListeCategories *lc, int id);   /* indice ou -1 */
const char *nomCategorie(const ListeCategories *lc, int id);               /* "?" si inconnue */

int         ajouterCategorieStruct(ListeCategories *lc, Categorie c);      /* utilise aussi par fichier.c */

void        ajouterCategorie(ListeCategories *lc);
void        afficherCategories(const ListeCategories *lc);
void        modifierCategorie(ListeCategories *lc);
void        supprimerCategorie(ListeCategories *lc, const struct Catalogue *cat);

void        menuCategories(ListeCategories *lc, struct Catalogue *cat);

#endif
