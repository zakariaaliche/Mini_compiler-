
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"
#include "TS.h"
#include "quad.h"

/* Déclarations externes (Flex) */
extern int   nb_ligne;
extern int   nb_col;
extern FILE *yyin;
extern int   yylex(void);
void        yyerror(const char *msg);

/* ── Compteurs d'erreurs ── */
int  nbErreursSemantiques = 0;
int  nbAvertissements     = 0;

/* ── Buffer conversions ── */
static char tmpStr[64];

/* ── Positions de sauts pour boucle for (globaux évitent le pb $<type>N) ── */
/* Pile de backpatch pour while imbriqués */
#define MAX_WHILE_DEPTH 64
static int whileDebutPile[MAX_WHILE_DEPTH];
static int whileBZPile[MAX_WHILE_DEPTH];
static int whileProfondeur = 0;

#define MAX_FOR_DEPTH 64
static int forTestPile[MAX_FOR_DEPTH];
static int forBZPile[MAX_FOR_DEPTH];
static int forProfondeur = 0;

/* ── Tampon multi-variable (liste a | b | c : type) ── */
char  pendingVars[1024];
char  SauvType[20];      /* type courant lors d'une déclaration */

/*─────────────────────────────────────────────────────────────────────────────
 * Macros de rapport d'erreurs (format demandé par le sujet)
 *───────────────────────────────────────────────────────────────────────────*/
#define ERR_SEM(entite, fmt, ...) \
    do { \
        fprintf(stderr, \
            "ERREUR SEMANTIQUE, ligne %d, colonne %d, '%s' : " fmt "\n", \
            nb_ligne, nb_col, (entite), ##__VA_ARGS__); \
        nbErreursSemantiques++; \
    } while(0)

#define AVERT(entite, fmt, ...) \
    do { \
        fprintf(stderr, \
            "AVERTISSEMENT, ligne %d, colonne %d, '%s' : " fmt "\n", \
            nb_ligne, nb_col, (entite), ##__VA_ARGS__); \
        nbAvertissements++; \
    } while(0)

%}

/* ── Union des types sémantiques ── */
%union {
    int    entier;
    float  reel;
    char  *str;
}

%start Programme

/* Tokens sans valeur */
%token mc_beginproject mc_endproject mc_setup mc_run
%token mc_define mc_const
%token mc_if mc_then mc_else mc_endif
%token mc_loop mc_while mc_endloop
%token mc_for mc_in mc_to mc_endfor
%token mc_and mc_or mc_non
%token mc_input mc_output
%token op_affect
%token op_ge op_le op_eq op_ne op_gt op_lt
%token err

/* Tokens avec valeur */
%token <str>    mc_integer mc_float
%token <str>    idf cst_chaine
%token <entier> cst_int
%token <reel>   cst_float

/* Types des non-terminaux */
%type <str>    DefineBody Expression FacteurSimple Terme ExprArith ExprComp ExprLogique
%type <entier> CondA CondB WhileA InstrBoucleWhile InstrBoucleFor

/* ── Priorité et associativité ── */
%left  mc_or
%left  mc_and
%right mc_non
%left  op_lt op_gt op_le op_ge op_eq op_ne
%left  '+' '-'
%left  '*' '/'
%right UMINUS

%%
/*============================================================================
 * Programme
 *===========================================================================*/
Programme
    : mc_beginproject idf ';'
        {
            if (rechercheType($2) != 0) {
                ERR_SEM($2, "Nom de programme deja utilise");
            } else {
                insererAvecType($2, NAT_PROG, "prog", nb_ligne, nb_col);
                printf("[Compilation] Debut du programme : %s\n", $2);
            }
            free($2);
        }
      mc_setup ':' PartieDeclaration
      mc_run   ':' '{' PartieInstruction '}'
      mc_endproject ';'
        {
            quadr("HALT", "vide", "vide", "vide");
            printf("[Compilation] Fin du programme : %d erreur(s) semantique(s), "
                   "%d avertissement(s).\n",
                   nbErreursSemantiques, nbAvertissements);
        }
    ;

/*============================================================================
 * Partie Déclaration
 *===========================================================================*/
PartieDeclaration
    : PartieDeclaration Declaration
    | /* vide */
    ;

Declaration
    : DeclSimple
    | DeclConstante
    ;

/*─────────────────────────────────────────────────────────────────────────────
 * DeclSimple : variable simple, liste, tableau, variable initialisée
 *───────────────────────────────────────────────────────────────────────────*/
DeclSimple
    : mc_define DefineBody ';'
    ;

DefineBody
    /* ── TABLEAU : define T : [type ; taille] ── */
    : idf ':' '[' Type ';' cst_int ']'
        {
            if (rechercheType($1) != 0) {
                ERR_SEM($1, "Double declaration du tableau");
            } else if ($6 <= 0) {
                ERR_SEM($1, "Taille du tableau doit etre > 0 (valeur donnee : %d)", $6);
            } else {
                insererTableau($1, SauvType, $6, nb_ligne, nb_col);
            }
            free($1);
        }

    /* ── VARIABLE INITIALISÉE entier : define x : integer = 5 ── */
    | idf ':' Type '=' cst_int
        {
            if (rechercheType($1) != 0) {
                ERR_SEM($1, "Double declaration");
            } else {
                /* Vérifier compatibilité type-valeur */
                if (strcmp(SauvType, "float") == 0) {
                    AVERT($1, "Affectation d'un entier a un flottant (conversion implicite)");
                }
                sprintf(tmpStr, "%d", $5);
                insererAvecType($1, NAT_IDF, SauvType, nb_ligne, nb_col);
                insererType($1, SauvType);
                mettreAJourValeur($1, tmpStr);
                quadr("=", tmpStr, "vide", $1);
            }
            free($1);
        }

    /* ── VARIABLE INITIALISÉE flottant : define x : float = 3.14 ── */
    | idf ':' Type '=' cst_float
        {
            if (rechercheType($1) != 0) {
                ERR_SEM($1, "Double declaration");
            } else {
                if (strcmp(SauvType, "integer") == 0) {
                    AVERT($1, "Affectation d'un reel a un entier (troncature)");
                }
                sprintf(tmpStr, "%f", $5);
                insererAvecType($1, NAT_IDF, SauvType, nb_ligne, nb_col);
                insererType($1, SauvType);
                mettreAJourValeur($1, tmpStr);
                quadr("=", tmpStr, "vide", $1);
            }
            free($1);
        }

    /* ── VARIABLE SIMPLE non initialisée : define x : integer ── */
    | idf ':' Type
        {
            if (rechercheType($1) != 0) {
                ERR_SEM($1, "Double declaration");
            } else {
                insererAvecType($1, NAT_IDF, SauvType, nb_ligne, nb_col);
                insererType($1, SauvType);
            }
            free($1);
        }

    /* ── LISTE DE VARIABLES : define a | b | c : integer ── */
    | MultiVarList ':' Type
        {
            /* Traiter toutes les variables en attente dans pendingVars */
            char tmp[1024];
            strncpy(tmp, pendingVars, sizeof(tmp) - 1);
            tmp[sizeof(tmp)-1] = '\0';
            char *tok = strtok(tmp, "|");
            while (tok) {
                /* Supprimer espaces en tête/fin */
                while (*tok == ' ' || *tok == '\t') tok++;
                char *fin = tok + strlen(tok) - 1;
                while (fin > tok && (*fin==' '||*fin=='\t')) *fin-- = '\0';
                if (*tok) {
                    if (rechercheType(tok) != 0) {
                        ERR_SEM(tok, "Double declaration");
                    } else {
                        insererAvecType(tok, NAT_IDF, SauvType, nb_ligne, nb_col);
                        insererType(tok, SauvType);
                    }
                }
                tok = strtok(NULL, "|");
            }
            pendingVars[0] = '\0';
        }
    ;

MultiVarList
    : MultiVarList '|' idf
        {
            strncat(pendingVars, "|",  sizeof(pendingVars)-strlen(pendingVars)-1);
            strncat(pendingVars, $3,   sizeof(pendingVars)-strlen(pendingVars)-1);
            free($3);
        }
    | idf '|' idf
        {
            strncpy(pendingVars, $1, sizeof(pendingVars)-1);
            pendingVars[sizeof(pendingVars)-1] = '\0';
            strncat(pendingVars, "|",  sizeof(pendingVars)-strlen(pendingVars)-1);
            strncat(pendingVars, $3,   sizeof(pendingVars)-strlen(pendingVars)-1);
            free($1); free($3);
        }
    ;

Type
    : mc_integer { strncpy(SauvType, $1, sizeof(SauvType)-1); free($1); }
    | mc_float   { strncpy(SauvType, $1, sizeof(SauvType)-1); free($1); }
    ;

/*─────────────────────────────────────────────────────────────────────────────
 * Déclaration constante : const Pi : float = 3.14159;
 *───────────────────────────────────────────────────────────────────────────*/
DeclConstante
    : mc_const idf ':' Type '=' cst_int ';'
        {
            if (rechercheType($2) != 0) {
                ERR_SEM($2, "Double declaration de la constante");
            } else {
                if (strcmp(SauvType, "float") == 0) {
                    AVERT($2, "Affectation d'un entier a une constante flottante");
                }
                sprintf(tmpStr, "%d", $6);
                insererConstante($2, SauvType, tmpStr, nb_ligne, nb_col);
                quadr("=", tmpStr, "vide", $2);
            }
            free($2);
        }
    | mc_const idf ':' Type '=' cst_float ';'
        {
            if (rechercheType($2) != 0) {
                ERR_SEM($2, "Double declaration de la constante");
            } else {
                if (strcmp(SauvType, "integer") == 0) {
                    AVERT($2, "Affectation d'un reel a une constante entiere (troncature)");
                }
                sprintf(tmpStr, "%f", $6);
                insererConstante($2, SauvType, tmpStr, nb_ligne, nb_col);
                quadr("=", tmpStr, "vide", $2);
            }
            free($2);
        }
    ;

/*============================================================================
 * Partie Instruction
 *===========================================================================*/
PartieInstruction
    : PartieInstruction Instruction
    | /* vide */
    ;

Instruction
    : InstrAffectation
    | InstrCondition
    | InstrBoucleWhile
    | InstrBoucleFor
    | InstrLecture
    | InstrEcriture
    | error ';'
        {
            fprintf(stderr,
                "ERREUR SYNTAXIQUE, ligne %d, colonne %d : "
                "instruction mal formee\n", nb_ligne, nb_col);
            yyerrok;
        }
    ;

/*=============================================================================
 * AFFECTATION
 *   Vérifications :
 *     - Variable déclarée ?
 *     - Affectation à une constante ?
 *     - Compatibilité de types (avertissement)
 *     - Tableau : accès avec indice ? vérifier nature
 *=============================================================================*/
InstrAffectation
    /* Variable simple : x <- expr */
    : idf op_affect Expression ';'
        {
            if (rechercheType($1) == 0) {
                ERR_SEM($1, "Variable non declaree");
            } else {
                Entree *e = rechercherEntree($1);
                if (e && strcmp(e->codeEntite, NAT_CST) == 0) {
                    ERR_SEM($1, "Modification d'une constante interdite");
                } else if (e && strcmp(e->codeEntite, NAT_TAB) == 0) {
                    ERR_SEM($1, "Affectation a un tableau sans indice");
                } else {
                    /* Vérification de compatibilité de types */
                    if (e && $3) {
                        Entree *eExpr = rechercherEntree($3);
                        if (eExpr && strlen(eExpr->typeEntite) > 0 &&
                            strlen(e->typeEntite) > 0 &&
                            strcmp(e->typeEntite, eExpr->typeEntite) != 0)
                        {
                            AVERT($1,
                                "Incompatibilite de type : '%s' est %s, "
                                "expression est %s",
                                $1, e->typeEntite, eExpr->typeEntite);
                        }
                        /* Marquer la variable comme initialisée */
                        mettreAJourValeur($1, $3);
                    }
                    quadr("=", $3 ? $3 : "0", "vide", $1);
                }
            }
            free($1);
            if ($3) free($3);
        }

    /* Tableau : T[i] <- expr */
    | idf '[' Expression ']' op_affect Expression ';'
        {
            if (rechercheType($1) == 0) {
                ERR_SEM($1, "Tableau non declare");
            } else {
                Entree *e = rechercherEntree($1);
                if (e && strcmp(e->codeEntite, NAT_TAB) != 0) {
                    ERR_SEM($1, "'%s' n'est pas un tableau", $1);
                } else {
                    /* Vérification d'index si connu à la compilation */
                    if (e && $3) {
                        char *endp;
                        long idx = strtol($3, &endp, 10);
                        if (*endp == '\0') {   /* index constant */
                            if (idx < 0) {
                                ERR_SEM($1, "Index negatif (%ld) pour le tableau '%s'", idx, $1);
                            } else if (idx >= (long)e->taille) {
                                ERR_SEM($1,
                                    "Index %ld hors bornes pour '%s' (taille = %d)",
                                    idx, $1, e->taille);
                            }
                        }
                    }
                    quadr("TAB=", $6 ? $6 : "0", $3 ? $3 : "0", $1);
                }
            }
            free($1);
            if ($3) free($3);
            if ($6) free($6);
        }
    ;

/*=============================================================================
 * CONDITION IF / ELSE
 *
 * Stratégie backpatch BZ/BR :
 *   CondA : émet BZ "?" → mémorise position
 *   CondB : émet BR "?" → patche BZ vers ici (début else)
 *   InstrCondition : patche BR vers ici (après endif)
 *=============================================================================*/
CondA
    : mc_if '(' ExprLogique ')' mc_then ':'
        {
            $<entier>$ = qc;
            quadr("BZ", "", $3, "vide");
            if ($3) free($3);
        }
    ;

CondB
    : CondA '{' PartieInstruction '}'
        {
            $<entier>$ = qc;
            quadr("BR", "", "vide", "vide");
            /* Patcher le BZ : destination = quad courant (début else) */
            sprintf(tmpStr, "%d", qc);
            updateQuad($<entier>1, 1, tmpStr);
        }
    ;

InstrCondition
    /* if-else */
    : CondB mc_else '{' PartieInstruction '}' mc_endif ';'
        {
            /* Patcher le BR : destination = quad courant (après endif) */
            sprintf(tmpStr, "%d", qc);
            updateQuad($<entier>1, 1, tmpStr);
        }
    /* if sans else */
    | CondA '{' PartieInstruction '}' mc_endif ';'
        {
            sprintf(tmpStr, "%d", qc);
            updateQuad($<entier>1, 1, tmpStr);
        }
    ;

/*=============================================================================
 * BOUCLE WHILE
 *
 * Schéma :
 *   L_debut : <évaluer condition>
 *             BZ L_fin
 *             <corps>
 *             BR L_debut
 *   L_fin :
 *=============================================================================*/
WhileA
    : mc_loop mc_while '('
        {
            if (whileProfondeur < MAX_WHILE_DEPTH) {
                whileDebutPile[whileProfondeur] = qc;
            }
            $<entier>$ = qc;
        }
    ;

InstrBoucleWhile
    : WhileA ExprLogique ')' '{'
        {
            quadr("BZ", "", $2, "vide");
            if ($2) free($2);
            if (whileProfondeur < MAX_WHILE_DEPTH) {
                whileBZPile[whileProfondeur] = qc - 1;
                whileProfondeur++;
            }
        }
      PartieInstruction '}' mc_endloop ';'
        {
            int debut, posBZ;
            if (whileProfondeur > 0) {
                whileProfondeur--;
                debut = whileDebutPile[whileProfondeur];
                posBZ = whileBZPile[whileProfondeur];
            } else {
                debut = $<entier>1;
                posBZ = qc - 1;
            }
            sprintf(tmpStr, "%d", debut);
            quadr("BR", tmpStr, "vide", "vide");
            sprintf(tmpStr, "%d", qc);
            updateQuad(posBZ, 1, tmpStr);
        }
    ;

/*=============================================================================
 * BOUCLE FOR
 *
 * Schéma :
 *   (=, debut, vide, var)
 *   L_test : (<=, var, fin, Tcond)
 *            (BZ, L_fin, Tcond, vide)
 *            <corps>
 *            (+, var, 1, Tinc)
 *            (=, Tinc, vide, var)
 *            (BR, L_test)
 *   L_fin :
 *=============================================================================*/
InstrBoucleFor
    : mc_for idf mc_in Expression mc_to Expression '{'
        {
            /* ── Vérifications sémantiques ── */
            if (rechercheType($2) == 0) {
                /* Variable de boucle non déclarée : on la crée automatiquement */
                AVERT($2, "Variable de boucle '%s' non declaree, creation implicite", $2);
                insererAvecType($2, NAT_IDF, "integer", nb_ligne, nb_col);
            } else {
                Entree *e = rechercherEntree($2);
                if (e && strcmp(e->codeEntite, NAT_CST) == 0) {
                    ERR_SEM($2, "Variable de boucle '%s' est une constante (interdit)", $2);
                } else if (e && strcmp(e->typeEntite, "float") == 0) {
                    AVERT($2, "Variable de boucle '%s' est de type float (utiliser integer)", $2);
                }
            }

            /* Vérifier bornes si constantes connues */
            if ($4 && $6) {
                char *ep1, *ep2;
                long debut = strtol($4, &ep1, 10);
                long fin   = strtol($6, &ep2, 10);
                if (*ep1 == '\0' && *ep2 == '\0' && debut > fin) {
                    AVERT($2, "Boucle for : borne debut (%ld) > borne fin (%ld), "
                              "corps jamais execute", debut, fin);
                }
            }

            /* 1. Initialiser : var = debut */
            quadr("=", $4 ? $4 : "0", "vide", $2);

            /* 2-4. Condition et BZ de sortie (empilés pour for imbriqués) */
            if (forProfondeur < MAX_FOR_DEPTH) {
                forTestPile[forProfondeur] = qc;
            }
            {
                char *tcond = strdup(nouvTemp());
                quadr("<=", $2, $6 ? $6 : "0", tcond);
                if (forProfondeur < MAX_FOR_DEPTH) {
                    forBZPile[forProfondeur] = qc;
                    forProfondeur++;
                }
                quadr("BZ", "", tcond, "vide");
                free(tcond);
            }

            if ($4) free($4);
            if ($6) free($6);
        }
      PartieInstruction '}' mc_endfor ';'
        {
            int testStart, posBZ;
            char *tinc;

            /* 5. Incrément : var = var + 1 */
            tinc = strdup(nouvTemp());
            quadr("+", $2, "1", tinc);
            quadr("=", tinc, "vide", $2);
            free(tinc);

            if (forProfondeur > 0) {
                forProfondeur--;
                testStart = forTestPile[forProfondeur];
                posBZ     = forBZPile[forProfondeur];
            } else {
                testStart = 0;
                posBZ     = qc - 1;
            }

            /* 6. Retour au début du test */
            sprintf(tmpStr, "%d", testStart);
            quadr("BR", tmpStr, "vide", "vide");

            /* 7. Patcher le BZ */
            sprintf(tmpStr, "%d", qc);
            updateQuad(posBZ, 1, tmpStr);

            free($2);
        }
    ;

/*=============================================================================
 * LECTURE / ÉCRITURE
 *=============================================================================*/
InstrLecture
    : mc_in '(' idf ')' ';'
        {
            if (rechercheType($3) == 0) {
                ERR_SEM($3, "Variable non declaree");
            } else {
                Entree *e = rechercherEntree($3);
                if (e && strcmp(e->codeEntite, NAT_CST) == 0) {
                    ERR_SEM($3, "Lecture dans une constante '%s' est interdite", $3);
                } else if (e && strcmp(e->codeEntite, NAT_TAB) == 0) {
                    ERR_SEM($3, "Lecture dans un tableau sans indice '%s'", $3);
                } else {
                    quadr("IN", "vide", "vide", $3);
                    /* Marquer comme initialisée */
                    if (e) mettreAJourValeur($3, "?");
                }
            }
            free($3);
        }
    ;

InstrEcriture
    : mc_output '(' ListeEcriture ')' ';'
    ;

ListeEcriture
    : ListeEcriture ',' ElemEcriture
    | ElemEcriture
    ;

ElemEcriture
    : cst_chaine
        {
            quadr("OUT", $1, "vide", "vide");
            free($1);
        }
    | Expression
        {
            quadr("OUT", $1 ? $1 : "0", "vide", "vide");
            if ($1) free($1);
        }
    ;

/*============================================================================
 * EXPRESSIONS
 *
 * Chaque règle retourne un pointeur vers le nom de la variable/temporaire
 * qui contient le résultat (ou NULL en cas d'erreur).
 *============================================================================*/

/* Accès tableau en lecture : T[i] */
FacteurSimple
    : idf '[' Expression ']'
        {
            Entree *e = rechercherEntree($1);
            if (!e || rechercheType($1) == 0) {
                ERR_SEM($1, "Tableau non declare");
                $$ = strdup("0");
            } else if (strcmp(e->codeEntite, NAT_TAB) != 0) {
                ERR_SEM($1, "'%s' n'est pas un tableau", $1);
                $$ = strdup("0");
            } else {
                /* Vérification d'index si connu */
                if ($3) {
                    char *endp;
                    long idx = strtol($3, &endp, 10);
                    if (*endp == '\0') {
                        if (idx < 0) {
                            ERR_SEM($1, "Index negatif (%ld) pour '%s'", idx, $1);
                        } else if (idx >= (long)e->taille) {
                            ERR_SEM($1,
                                "Index %ld hors bornes pour '%s' (taille = %d)",
                                idx, $1, e->taille);
                        }
                    }
                }
                char *tmp = strdup(nouvTemp());
                quadr("=TAB", $1, $3 ? $3 : "0", tmp);
                $$ = tmp;
            }
            free($1);
            if ($3) free($3);
        }

    | idf
        {
            if (rechercheType($1) == 0) {
                ERR_SEM($1, "Variable non declaree");
                $$ = strdup("0");
                free($1);
            } else {
                Entree *e = rechercherEntree($1);
                /* Avertissement variable non initialisée */
                if (e &&
                    strcmp(e->codeEntite, NAT_IDF) == 0 &&
                    strlen(e->valeur) == 0)
                {
                    AVERT($1, "Variable '%s' utilisee avant initialisation", $1);
                }
                $$ = $1;
            }
        }

    | cst_int
        {
            /* Vérifier bornes 16 bits */
            if ($1 < -32768 || $1 > 32767) {
                fprintf(stderr,
                    "ERREUR LEXICALE, ligne %d, colonne %d, '%d' : "
                    "constante entiere hors bornes [-32768..32767]\n",
                    nb_ligne, nb_col, $1);
                nbErreursSemantiques++;
            }
            sprintf(tmpStr, "%d", $1);
            $$ = strdup(tmpStr);
        }

    | cst_float
        {
            sprintf(tmpStr, "%f", $1);
            $$ = strdup(tmpStr);
        }

    | '(' Expression ')'
        { $$ = $2; }

    | '-' FacteurSimple %prec UMINUS
        {
            char *tmp = strdup(nouvTemp());
            quadr("UMINUS", $2, "vide", tmp);
            $$ = tmp;
            if ($2) free($2);
        }

    | mc_non FacteurSimple
        {
            char *tmp = strdup(nouvTemp());
            quadr("NOT", $2, "vide", tmp);
            $$ = tmp;
            if ($2) free($2);
        }
    ;

Terme
    : Terme '*' FacteurSimple
        {
            char *tmp = strdup(nouvTemp());
            quadr("*", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | Terme '/' FacteurSimple
        {
            /* Vérification division par zéro à la compilation */
            if ($3 && (strcmp($3, "0") == 0 || strcmp($3, "0.000000") == 0)) {
                ERR_SEM("/", "Division par zero detectee a la compilation");
                $$ = strdup("0");
                if ($1) free($1); if ($3) free($3);
            } else {
                char *tmp = strdup(nouvTemp());
                quadr("/", $1, $3, tmp);
                if ($1) free($1); if ($3) free($3);
                $$ = tmp;
            }
        }
    | FacteurSimple  { $$ = $1; }
    ;

ExprArith
    : ExprArith '+' Terme
        {
            char *tmp = strdup(nouvTemp());
            quadr("+", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith '-' Terme
        {
            char *tmp = strdup(nouvTemp());
            quadr("-", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | Terme  { $$ = $1; }
    ;

ExprComp
    : ExprArith op_gt ExprArith
        {
            char *tmp = strdup(nouvTemp());
            quadr(">", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith op_lt ExprArith
        {
            char *tmp = strdup(nouvTemp());
            quadr("<", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith op_ge ExprArith
        {
            char *tmp = strdup(nouvTemp());
            quadr(">=", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith op_le ExprArith
        {
            char *tmp = strdup(nouvTemp());
            quadr("<=", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith op_eq ExprArith
        {
            char *tmp = strdup(nouvTemp());
            quadr("==", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith op_ne ExprArith
        {
            char *tmp = strdup(nouvTemp());
            quadr("!=", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprArith  { $$ = $1; }
    ;

ExprLogique
    : ExprLogique mc_and ExprComp
        {
            char *tmp = strdup(nouvTemp());
            quadr("AND", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprLogique mc_or ExprComp
        {
            char *tmp = strdup(nouvTemp());
            quadr("OR", $1, $3, tmp);
            if ($1) free($1); if ($3) free($3);
            $$ = tmp;
        }
    | ExprComp  { $$ = $1; }
    ;

Expression
    : ExprLogique  { $$ = $1; }
    ;

%%
/*============================================================================
 * yyerror : erreur syntaxique (format sujet)
 *============================================================================*/
void yyerror(const char *msg) {
    fprintf(stderr,
        "ERREUR SYNTAXIQUE, ligne %d, colonne %d, '%s'\n",
        nb_ligne, nb_col, msg);
}

/*============================================================================
 * MAIN
 *============================================================================*/
int main(int argc, char *argv[]) {
    FILE *fichierEntree = stdin;

    printf("========================================================\n");
    printf("  Compilateur ProLang - USTHB Faculte Informatique\n");
    printf("  2025-2026\n");
    printf("========================================================\n\n");

    if (argc > 1) {
        fichierEntree = fopen(argv[1], "r");
        if (!fichierEntree) {
            perror(argv[1]);
            return 1;
        }
        yyin = fichierEntree;
        printf("[Source] %s\n\n", argv[1]);
    }

    initTS();
    initQuads();
    pendingVars[0] = '\0';
    SauvType[0]    = '\0';

    int res = yyparse();

    if (fichierEntree != stdin)
        fclose(fichierEntree);

    /* ── Bilan global ── */
    printf("\n========================================================\n");
    printf("  BILAN DE COMPILATION\n");
    printf("  Erreurs semantiques : %d\n", nbErreursSemantiques);
    printf("  Avertissements      : %d\n", nbAvertissements);
    int total = nbErreursSemantiques;
    if (total == 0)
        printf("  => Compilation reussie sans erreur.\n");
    else
        printf("  => Compilation echouee (%d erreur(s)).\n", total);
    printf("========================================================\n\n");

    /* ── Table des symboles ── */
    afficher();

    /* ── Quadruplets bruts ── */
    printf("=== Code intermediaire BRUT ===\n");
    afficher_qdr();

    /* ── Optimisation ── */
    if (qc > 0 && total == 0) {
        optimiserQuads();
        printf("=== Code intermediaire OPTIMISE ===\n");
        afficher_qdr();

        /* ── Code assembleur 8086 ── */
        genererCode8086("output.asm");
    } else if (total > 0) {
        printf("[INFO] Generation de code ignoree (erreurs semantiques).\n");
    }

    libererTS();
    return (res || total > 0) ? 1 : 0;
}
