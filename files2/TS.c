

#include "TS.h"

/* ─── Variables globales ─────────────────────────────────────────────────── */
Entree *tableSymboles[TAILLE_TS];
int     adresseCompteur = 0;

/*-----------------------------------------------------------------------------
 * hachage : transforme un nom en indice dans [0, TAILLE_TS-1]
 *---------------------------------------------------------------------------*/
int hachage(const char *nom) {
    unsigned long somme = 0;
    int i;
    for (i = 0; nom[i] != '\0'; i++) {
        somme = somme * 31 + (unsigned char)nom[i];
    }
    return (int)(somme % TAILLE_TS);
}

/*-----------------------------------------------------------------------------
 * initTS : initialise toutes les alvéoles à NULL
 *---------------------------------------------------------------------------*/
void initTS(void) {
    int i;
    for (i = 0; i < TAILLE_TS; i++) {
        tableSymboles[i] = NULL;
    }
    adresseCompteur = 0;
}

/*-----------------------------------------------------------------------------
 * inserer : insère un nom avec nature donnée (sans type encore)
 *---------------------------------------------------------------------------*/
void inserer(const char *nom, const char *nature) {
    int indice = hachage(nom);
    Entree *courant = tableSymboles[indice];

    /* Vérifier si déjà présent */
    while (courant != NULL) {
        if (strcmp(courant->nomEntite, nom) == 0) return; /* déjà inséré */
        courant = courant->suivant;
    }

    /* Créer nouvelle entrée */
    Entree *nouvelle = (Entree *)malloc(sizeof(Entree));
    if (!nouvelle) { fprintf(stderr, "Erreur malloc TS\n"); exit(1); }

    strncpy(nouvelle->nomEntite,   nom,    MAX_NOM    - 1);
    strncpy(nouvelle->codeEntite,  nature, MAX_NATURE - 1);
    nouvelle->nomEntite[MAX_NOM - 1]      = '\0';
    nouvelle->codeEntite[MAX_NATURE - 1]  = '\0';
    nouvelle->typeEntite[0] = '\0';
    nouvelle->valeur[0]     = '\0';
    nouvelle->taille        = 0;
    nouvelle->adresse       = adresseCompteur++;
    nouvelle->ligne         = 0;
    nouvelle->colonne       = 0;

    /* Insertion en tête (LIFO) */
    nouvelle->suivant         = tableSymboles[indice];
    tableSymboles[indice]     = nouvelle;
}

/*-----------------------------------------------------------------------------
 * insererAvecType : insère avec type, ligne et colonne
 *---------------------------------------------------------------------------*/
void insererAvecType(const char *nom, const char *nature,
                     const char *type, int ligne, int col) {
    inserer(nom, nature);
    Entree *e = rechercherEntree(nom);
    if (e) {
        strncpy(e->typeEntite, type, MAX_TYPE - 1);
        e->typeEntite[MAX_TYPE - 1] = '\0';
        e->ligne   = ligne;
        e->colonne = col;
    }
}

/*-----------------------------------------------------------------------------
 * insererConstante
 *---------------------------------------------------------------------------*/
void insererConstante(const char *nom, const char *type,
                      const char *valeur, int ligne, int col) {
    inserer(nom, NAT_CST);
    Entree *e = rechercherEntree(nom);
    if (e) {
        strncpy(e->typeEntite,  type,   MAX_TYPE   - 1);
        strncpy(e->valeur,      valeur, MAX_VALEUR - 1);
        e->typeEntite[MAX_TYPE   - 1] = '\0';
        e->valeur[MAX_VALEUR    - 1] = '\0';
        e->ligne   = ligne;
        e->colonne = col;
    }
}

/*-----------------------------------------------------------------------------
 * insererTableau
 *---------------------------------------------------------------------------*/
void insererTableau(const char *nom, const char *type,
                    int taille, int ligne, int col) {
    inserer(nom, NAT_TAB);
    Entree *e = rechercherEntree(nom);
    if (e) {
        strncpy(e->typeEntite, type, MAX_TYPE - 1);
        e->typeEntite[MAX_TYPE - 1] = '\0';
        e->taille  = taille;
        e->ligne   = ligne;
        e->colonne = col;
        /* L'adresse occupe taille cases */
        e->adresse = adresseCompteur;
        adresseCompteur += taille;
    }
}

/*-----------------------------------------------------------------------------
 * rechercherEntree : retourne le pointeur sur l'entrée ou NULL
 *---------------------------------------------------------------------------*/
Entree *rechercherEntree(const char *nom) {
    int indice = hachage(nom);
    Entree *courant = tableSymboles[indice];
    while (courant != NULL) {
        if (strcmp(courant->nomEntite, nom) == 0) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

/*-----------------------------------------------------------------------------
 * rechercheType : 1 si l'entrée existe ET a un type, 0 sinon
 *---------------------------------------------------------------------------*/
int rechercheType(const char *nom) {
    Entree *e = rechercherEntree(nom);
    if (e == NULL) return 0;
    if (strlen(e->typeEntite) == 0) return 0;
    return 1;
}

/*-----------------------------------------------------------------------------
 * insererType : mettre le type dans une entrée existante
 *---------------------------------------------------------------------------*/
void insererType(const char *nom, const char *type) {
    Entree *e = rechercherEntree(nom);
    if (e) {
        strncpy(e->typeEntite, type, MAX_TYPE - 1);
        e->typeEntite[MAX_TYPE - 1] = '\0';
    }
}

/*-----------------------------------------------------------------------------
 * mettreAJourValeur
 *---------------------------------------------------------------------------*/
void mettreAJourValeur(const char *nom, const char *valeur) {
    Entree *e = rechercherEntree(nom);
    if (e) {
        strncpy(e->valeur, valeur, MAX_VALEUR - 1);
        e->valeur[MAX_VALEUR - 1] = '\0';
    }
}

/*-----------------------------------------------------------------------------
 * afficher : affiche la table des symboles (format tabulaire)
 *---------------------------------------------------------------------------*/
void afficher(void) {
    int i;
    printf("\n/****************** Table des Symboles ******************/\n");
    printf("%-5s | %-20s | %-10s | %-10s | %-10s | %-6s | %s\n",
           "Adr", "NomEntite", "CodeEntite", "TypeEntite", "Valeur", "Taille", "Ligne");
    printf("%-5s-+-%-20s-+-%-10s-+-%-10s-+-%-10s-+-%-6s-+-%s\n",
           "-----", "--------------------", "----------",
           "----------", "----------", "------", "-----");
    for (i = 0; i < TAILLE_TS; i++) {
        Entree *courant = tableSymboles[i];
        while (courant != NULL) {
            printf("%-5d | %-20s | %-10s | %-10s | %-10s | %-6d | %d\n",
                   courant->adresse,
                   courant->nomEntite,
                   courant->codeEntite,
                   strlen(courant->typeEntite) ? courant->typeEntite : "-",
                   strlen(courant->valeur)     ? courant->valeur     : "-",
                   courant->taille,
                   courant->ligne);
            courant = courant->suivant;
        }
    }
    printf("/*********************************************************/\n\n");
}

/*-----------------------------------------------------------------------------
 * libererTS : libère toute la mémoire allouée
 *---------------------------------------------------------------------------*/
void libererTS(void) {
    int i;
    for (i = 0; i < TAILLE_TS; i++) {
        Entree *courant = tableSymboles[i];
        while (courant != NULL) {
            Entree *tmp = courant->suivant;
            free(courant);
            courant = tmp;
        }
        tableSymboles[i] = NULL;
    }
}