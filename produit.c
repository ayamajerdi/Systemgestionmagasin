#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "produit.h"

/* =====================================================================
   OUTILS DE SAISIE (fgets + sscanf : plus sur que scanf)
   ===================================================================== */

int lireEntier(const char *message)
{
    char ligne[64];
    int valeur;
    char reste;

    while (1) {
        printf("%s", message);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            printf("\nFin de la saisie.\n");
            exit(0);
        }
        /* %d puis un caractere en trop => saisie invalide (ex: "12abc") */
        if (sscanf(ligne, "%d %c", &valeur, &reste) == 1)
            return valeur;
        printf("  Erreur : entrez un nombre entier.\n");
    }
}

float lireReel(const char *message)
{
    char ligne[64];
    float valeur;
    char reste;

    while (1) {
        printf("%s", message);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            printf("\nFin de la saisie.\n");
            exit(0);
        }
        if (sscanf(ligne, "%f %c", &valeur, &reste) == 1)
            return valeur;
        printf("  Erreur : entrez un nombre (ex: 12.5).\n");
    }
}

void lireChaine(const char *message, char *dest, int taille)
{
    int i, longueur;
    int trouve;

    while (1) {
        printf("%s", message);
        if (fgets(dest, taille, stdin) == NULL) {
            printf("\nFin de la saisie.\n");
            exit(0);
        }
        longueur = (int)strlen(dest);

        /* on enleve le '\n' ; s'il n'y en a pas, la ligne etait trop longue */
        trouve = 0;
        for (i = 0; i < longueur; i++) {
            if (dest[i] == '\n') {
                dest[i] = '\0';
                trouve = 1;
                break;
            }
        }
        if (!trouve) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;                       /* vider le reste de la ligne */
        }
        if (dest[0] != '\0')
            return;
        printf("  Erreur : le texte ne peut pas etre vide.\n");
    }
}

int comparerSansCasse(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int ca = tolower((unsigned char)a[i]);
        int cb = tolower((unsigned char)b[i]);
        if (ca != cb)
            return ca - cb;
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

/* 1 si 'motif' apparait dans 'texte' (sans tenir compte des majuscules) */
int contientSansCasse(const char *texte, const char *motif)
{
    char t[TAILLE_NOM], m[TAILLE_NOM];
    int i;

    for (i = 0; texte[i] != '\0' && i < TAILLE_NOM - 1; i++)
        t[i] = (char)tolower((unsigned char)texte[i]);
    t[i] = '\0';
    for (i = 0; motif[i] != '\0' && i < TAILLE_NOM - 1; i++)
        m[i] = (char)tolower((unsigned char)motif[i]);
    m[i] = '\0';

    return strstr(t, m) != NULL;
}

/* =====================================================================
   CATALOGUE (tableau dynamique)
   ===================================================================== */

int initCatalogue(Catalogue *c)
{
    c->nb = 0;
    c->capacite = 4;
    c->tab = malloc(c->capacite * sizeof(Produit));
    if (c->tab == NULL) {
        c->capacite = 0;
        printf("Erreur : memoire insuffisante.\n");
        return 0;
    }
    return 1;
}

void libererCatalogue(Catalogue *c)
{
    free(c->tab);
    c->tab = NULL;
    c->nb = 0;
    c->capacite = 0;
}

/* Agrandit le tableau (x2) quand il est plein. Retourne 1 si OK. */
static int agrandirCatalogue(Catalogue *c)
{
    Produit *nouveau;
    int nouvelleCapacite;

    if (c->nb < c->capacite)
        return 1;

    nouvelleCapacite = (c->capacite == 0) ? 4 : c->capacite * 2;
    nouveau = realloc(c->tab, nouvelleCapacite * sizeof(Produit));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante (realloc).\n");
        return 0;           /* l'ancien tableau reste valide */
    }
    c->tab = nouveau;
    c->capacite = nouvelleCapacite;
    return 1;
}

int rechercherProduitParId(const Catalogue *c, int id)
{
    int i;
    for (i = 0; i < c->nb; i++) {
        if (c->tab[i].id == id)
            return i;
    }
    return -1;
}

/* Ajout sans saisie (pour le chargement depuis les fichiers) */
int ajouterProduitStruct(Catalogue *c, Produit p)
{
    if (!agrandirCatalogue(c))
        return 0;
    c->tab[c->nb] = p;      /* copie de la structure */
    c->nb++;
    return 1;
}

int categorieUtilisee(const Catalogue *c, int idCategorie)
{
    int i;
    for (i = 0; i < c->nb; i++) {
        if (c->tab[i].categorie == idCategorie)
            return 1;
    }
    return 0;
}

/* =====================================================================
   AJOUT
   ===================================================================== */

void ajouterProduit(Catalogue *c, const ListeCategories *lc)
{
    Produit p;

    if (lc->nb == 0) {
        printf("Aucune categorie : creez d'abord une categorie.\n");
        return;
    }

    printf("\n--- Ajouter un produit ---\n");

    /* identifiant unique et positif */
    while (1) {
        p.id = lireEntier("Identifiant : ");
        if (p.id <= 0)
            printf("  Erreur : l'identifiant doit etre positif.\n");
        else if (rechercherProduitParId(c, p.id) != -1)
            printf("  Erreur : cet identifiant existe deja.\n");
        else
            break;
    }

    lireChaine("Nom : ", p.nom, TAILLE_NOM);

    afficherCategories(lc);
    while (1) {
        p.categorie = lireEntier("Id de la categorie : ");
        if (rechercherCategorieParId(lc, p.categorie) == -1)
            printf("  Erreur : categorie inexistante.\n");
        else
            break;
    }

    while (1) {
        p.prix = lireReel("Prix : ");
        if (p.prix <= 0)
            printf("  Erreur : le prix doit etre strictement positif.\n");
        else
            break;
    }

    while (1) {
        p.quantite = lireEntier("Quantite : ");
        if (p.quantite < 0)
            printf("  Erreur : la quantite doit etre >= 0.\n");
        else
            break;
    }

    while (1) {
        p.seuilAlerte = lireEntier("Seuil d'alerte : ");
        if (p.seuilAlerte < 0)
            printf("  Erreur : le seuil doit etre >= 0.\n");
        else
            break;
    }

    if (ajouterProduitStruct(c, p))
        printf("Produit ajoute avec succes.\n");
}

/* =====================================================================
   AFFICHAGE / RECHERCHE
   ===================================================================== */

static void afficherEntete(void)
{
    printf("\n%-5s %-20s %-18s %9s %8s %7s\n",
           "ID", "Nom", "Categorie", "Prix", "Quantite", "Seuil");
    printf("--------------------------------------------------------------------\n");
}

static void afficherUnProduit(const Produit *p, const ListeCategories *lc)
{
    printf("%-5d %-20s %-18s %9.2f %8d %7d\n",
           p->id, p->nom, nomCategorie(lc, p->categorie),
           p->prix, p->quantite, p->seuilAlerte);
}

void afficherProduits(const Catalogue *c, const ListeCategories *lc)
{
    int i;

    if (c->nb == 0) {
        printf("Aucun produit dans le catalogue.\n");
        return;
    }
    afficherEntete();
    for (i = 0; i < c->nb; i++)
        afficherUnProduit(&c->tab[i], lc);
}

void rechercherProduit(const Catalogue *c, const ListeCategories *lc)
{
    int choix, i, id, trouves = 0;
    char nom[TAILLE_NOM];

    printf("\n--- Rechercher un produit ---\n");
    printf("1. Par identifiant\n2. Par nom\n");
    choix = lireEntier("Choix : ");

    if (choix == 1) {
        id = lireEntier("Identifiant : ");
        i = rechercherProduitParId(c, id);
        if (i == -1) {
            printf("Produit introuvable.\n");
        } else {
            afficherEntete();
            afficherUnProduit(&c->tab[i], lc);
        }
    } else if (choix == 2) {
        lireChaine("Nom (ou une partie du nom) : ", nom, TAILLE_NOM);
        for (i = 0; i < c->nb; i++) {
            if (contientSansCasse(c->tab[i].nom, nom)) {
                if (trouves == 0)
                    afficherEntete();
                afficherUnProduit(&c->tab[i], lc);
                trouves++;
            }
        }
        if (trouves == 0)
            printf("Aucun produit ne correspond.\n");
    } else {
        printf("Choix invalide.\n");
    }
}

/* =====================================================================
   MODIFICATION
   ===================================================================== */

void modifierProduit(Catalogue *c, const ListeCategories *lc)
{
    int id, i, choix;
    Produit *p;               /* pointeur vers le produit a modifier */

    printf("\n--- Modifier un produit ---\n");
    id = lireEntier("Identifiant du produit : ");
    i = rechercherProduitParId(c, id);
    if (i == -1) {
        printf("Produit introuvable.\n");
        return;
    }
    p = &c->tab[i];

    do {
        afficherEntete();
        afficherUnProduit(p, lc);
        printf("\n1. Nom\n2. Categorie\n3. Prix\n4. Quantite\n5. Seuil d'alerte\n0. Terminer\n");
        choix = lireEntier("Que modifier ? ");

        switch (choix) {
        case 1:
            lireChaine("Nouveau nom : ", p->nom, TAILLE_NOM);
            break;
        case 2: {
            int nouvelle;
            afficherCategories(lc);
            nouvelle = lireEntier("Nouvel id de categorie : ");
            if (rechercherCategorieParId(lc, nouvelle) == -1)
                printf("  Erreur : categorie inexistante.\n");
            else
                p->categorie = nouvelle;
            break;
        }
        case 3: {
            float nouveauPrix = lireReel("Nouveau prix : ");
            if (nouveauPrix <= 0)
                printf("  Erreur : le prix doit etre strictement positif.\n");
            else
                p->prix = nouveauPrix;
            break;
        }
        case 4: {
            int q = lireEntier("Nouvelle quantite : ");
            if (q < 0)
                printf("  Erreur : la quantite doit etre >= 0.\n");
            else
                p->quantite = q;
            break;
        }
        case 5: {
            int s = lireEntier("Nouveau seuil d'alerte : ");
            if (s < 0)
                printf("  Erreur : le seuil doit etre >= 0.\n");
            else
                p->seuilAlerte = s;
            break;
        }
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);

    printf("Modification terminee.\n");
}

/* =====================================================================
   SUPPRESSION
   ===================================================================== */

void supprimerProduit(Catalogue *c)
{
    int id, i, j;
    char rep[8];

    printf("\n--- Supprimer un produit ---\n");
    id = lireEntier("Identifiant du produit : ");
    i = rechercherProduitParId(c, id);
    if (i == -1) {
        printf("Produit introuvable.\n");
        return;
    }

    printf("Supprimer \"%s\" ? (o/n) : ", c->tab[i].nom);
    if (fgets(rep, sizeof(rep), stdin) == NULL || (rep[0] != 'o' && rep[0] != 'O')) {
        printf("Suppression annulee.\n");
        return;
    }

    /* on decale les elements suivants d'une case vers la gauche */
    for (j = i; j < c->nb - 1; j++)
        c->tab[j] = c->tab[j + 1];
    c->nb--;
    printf("Produit supprime.\n");
}

/* =====================================================================
   TRI (tri par selection)
   ===================================================================== */

/* < 0 si a doit etre avant b, > 0 sinon (ordre croissant) */
static int comparerProduits(const Produit *a, const Produit *b, int critere)
{
    if (critere == 1)
        return comparerSansCasse(a->nom, b->nom);
    if (critere == 2)
        return (a->prix > b->prix) - (a->prix < b->prix);
    return a->quantite - b->quantite;
}

void trierProduits(Catalogue *c, const ListeCategories *lc)
{
    int critere, ordre, i, j, indice;
    Produit temp;

    if (c->nb < 2) {
        printf("Pas assez de produits a trier.\n");
        return;
    }

    printf("\n--- Trier les produits ---\n");
    printf("1. Par nom\n2. Par prix\n3. Par quantite\n");
    critere = lireEntier("Critere : ");
    if (critere < 1 || critere > 3) {
        printf("Choix invalide.\n");
        return;
    }
    printf("1. Croissant\n2. Decroissant\n");
    ordre = lireEntier("Ordre : ");
    if (ordre != 1 && ordre != 2) {
        printf("Choix invalide.\n");
        return;
    }

    for (i = 0; i < c->nb - 1; i++) {
        indice = i;                       /* indice du "meilleur" element */
        for (j = i + 1; j < c->nb; j++) {
            int cmp = comparerProduits(&c->tab[j], &c->tab[indice], critere);
            if ((ordre == 1 && cmp < 0) || (ordre == 2 && cmp > 0))
                indice = j;
        }
        if (indice != i) {                /* echange des deux structures */
            temp = c->tab[i];
            c->tab[i] = c->tab[indice];
            c->tab[indice] = temp;
        }
    }
    afficherProduits(c, lc);
}

/* =====================================================================
   MENU
   ===================================================================== */

void menuProduits(Catalogue *c, const ListeCategories *lc)
{
    int choix;

    do {
        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("1. Ajouter un produit\n");
        printf("2. Afficher les produits\n");
        printf("3. Rechercher un produit\n");
        printf("4. Modifier un produit\n");
        printf("5. Supprimer un produit\n");
        printf("6. Trier les produits\n");
        printf("0. Retour\n");
        choix = lireEntier("Votre choix : ");

        switch (choix) {
        case 1: ajouterProduit(c, lc);   break;
        case 2: afficherProduits(c, lc); break;
        case 3: rechercherProduit(c, lc); break;
        case 4: modifierProduit(c, lc);  break;
        case 5: supprimerProduit(c);     break;
        case 6: trierProduits(c, lc);    break;
        case 0: break;
        default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
}
