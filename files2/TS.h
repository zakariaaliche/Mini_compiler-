#ifndef TS_H
#define TS_H



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── Constantes ─────────────────────────────────────────────────────────── */
#define TAILLE_TS       211      /* Taille de la table (nombre premier) */
#define MAX_NOM         50
#define MAX_TYPE        20
#define MAX_NATURE      20
#define MAX_VALEUR      50

/* ─── Natures possibles ──────────────────────────────────────────────────── */
#define NAT_IDF         "idf"
#define NAT_CST         "cst"
#define NAT_TAB         "tab"
#define NAT_PROG        "prog"
#define NAT_TEMP        "tmp"

/* ─── Structure d'une entrée dans la TS ─────────────────────────────────── */
typedef struct Entree {
    char nomEntite[MAX_NOM];      /* Nom de l'identificateur */
    char codeEntite[MAX_NATURE];  /* Nature : idf, cst, tab, prog */
    char typeEntite[MAX_TYPE];    /* Type : integer, float, vide */
    char valeur[MAX_VALEUR];      /* Valeur (pour constantes initialisées) */
    int  taille;                  /* Taille (pour tableaux) */
    int  adresse;                 /* Adresse mémoire relative */
    int  ligne;                   /* Ligne de déclaration */
    int  colonne;                 /* Colonne de déclaration */
    struct Entree *suivant;       /* Chainage (résolution collision) */
} Entree;

/* ─── Table de hachage (tableau de listes chaînées) ─────────────────────── */
extern Entree *tableSymboles[TAILLE_TS];
extern int     adresseCompteur;

/* ─── Prototypes ─────────────────────────────────────────────────────────── */

/* Fonction de hachage : h(k) = somme_ascii(k) mod TAILLE_TS */
int     hachage(const char *nom);

/* Initialiser la table */
void    initTS(void);

/* Insérer un identificateur (nature "idf" par défaut) */
void    inserer(const char *nom, const char *nature);

/* Insérer avec type */
void    insererAvecType(const char *nom, const char *nature, const char *type, int ligne, int col);

/* Insérer une constante avec valeur */
void    insererConstante(const char *nom, const char *type, const char *valeur, int ligne, int col);

/* Insérer un tableau */
void    insererTableau(const char *nom, const char *type, int taille, int ligne, int col);

/* Rechercher une entrée – retourne le pointeur ou NULL */
Entree *rechercherEntree(const char *nom);

/* Rechercher et retourner 1 si trouvée avec type non vide, 0 sinon */
int     rechercheType(const char *nom);

/* Insérer le type dans une entrée existante */
void    insererType(const char *nom, const char *type);

/* Mettre à jour la valeur d'une entrée */
void    mettreAJourValeur(const char *nom, const char *valeur);

/* Afficher la table des symboles */
void    afficher(void);

/* Libérer la mémoire */
void    libererTS(void);

#endif /* TS_H */