

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "quad.h"
#include "TS.h"

/* ─── Variables globales ─────────────────────────────────────────────────── */
qdr quad[MAX_QUADS];
int qc      = 0;
int tempCpt = 0;

static char tmpBuf[64];

/*-----------------------------------------------------------------------------
 * initQuads
 *---------------------------------------------------------------------------*/
void initQuads(void) {
    qc      = 0;
    tempCpt = 0;
}

/*-----------------------------------------------------------------------------
 * quadr : ajouter un quadruplet
 *---------------------------------------------------------------------------*/
void quadr(const char *opr, const char *op1,
           const char *op2, const char *res) {
    if (qc >= MAX_QUADS) {
        fprintf(stderr, "[QUAD] Erreur : table de quadruplets pleine !\n");
        return;
    }
    strncpy(quad[qc].oper, opr, MAX_FIELD - 1);
    strncpy(quad[qc].op1,  op1, MAX_FIELD - 1);
    strncpy(quad[qc].op2,  op2, MAX_FIELD - 1);
    strncpy(quad[qc].res,  res, MAX_FIELD - 1);
    quad[qc].oper[MAX_FIELD-1] = '\0';
    quad[qc].op1 [MAX_FIELD-1] = '\0';
    quad[qc].op2 [MAX_FIELD-1] = '\0';
    quad[qc].res [MAX_FIELD-1] = '\0';
    qc++;
}

/*-----------------------------------------------------------------------------
 * updateQuad : mise à jour d'un champ d'un quadruplet existant
 *   col : 0=oper  1=op1  2=op2  3=res
 *---------------------------------------------------------------------------*/
void updateQuad(int num, int col, const char *val) {
    if (num < 0 || num >= qc) return;
    switch (col) {
        case 0: strncpy(quad[num].oper, val, MAX_FIELD-1); break;
        case 1: strncpy(quad[num].op1,  val, MAX_FIELD-1); break;
        case 2: strncpy(quad[num].op2,  val, MAX_FIELD-1); break;
        case 3: strncpy(quad[num].res,  val, MAX_FIELD-1); break;
    }
}

/*-----------------------------------------------------------------------------
 * nextQuad : retourne l'indice du prochain quadruplet à émettre
 *---------------------------------------------------------------------------*/
int nextQuad(void) {
    return qc;
}

/*-----------------------------------------------------------------------------
 * nouvTemp : génère un nom de temporaire "T0", "T1", ...
 *---------------------------------------------------------------------------*/
char *nouvTemp(void) {
    sprintf(tmpBuf, "T%d", tempCpt++);
    inserer(tmpBuf, NAT_TEMP);
    return tmpBuf;
}

char *intToStr(int n) {
    sprintf(tmpBuf, "%d", n);
    return tmpBuf;
}

/*-----------------------------------------------------------------------------
 * afficher_qdr : affiche la table de quadruplets
 *---------------------------------------------------------------------------*/
void afficher_qdr(void) {
    int i;
    printf("\n/******************** Les Quadruplets ********************/\n");
    printf("%-5s | %-12s | %-16s | %-16s | %-14s\n",
           "Num", "Operateur", "Operande1", "Operande2", "Resultat");
    printf("------+--------------+------------------+------------------+----------------\n");
    for (i = 0; i < qc; i++) {
        printf("%-5d | %-12s | %-16s | %-16s | %-14s\n",
               i, quad[i].oper, quad[i].op1, quad[i].op2, quad[i].res);
    }
    printf("/*********************************************************/\n\n");
}

/*=============================================================================
 * OPTIMISATION
 *============================================================================*/

/* Vérifie si une chaîne est un nombre */
static int estNombre(const char *s) {
    if (!s || !*s) return 0;
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    int chiffres = 0, points = 0;
    while (*p) {
        if (isdigit((unsigned char)*p)) { chiffres++; p++; }
        else if (*p == '.' && !points) { points++; p++; }
        else return 0;
    }
    return chiffres > 0;
}

static double toDouble(const char *s) { return atof(s); }

static void doubleVersStr(double v, char *buf, int sz) {
    if (v == (long long)v)
        snprintf(buf, sz, "%lld", (long long)v);
    else
        snprintf(buf, sz, "%g", v);
}

/*-----------------------------------------------------------------------------
 * Passe 1 : Propagation de constantes
 *   (=, K, vide, Tn)  puis utilisation de Tn → remplacer par K directement
 *---------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------
 * Passe 0 : Propagation de copie (cours)
 *   (=, src, vide, dst)  =>  remplacer dst par src si pas réaffectation
 *---------------------------------------------------------------------------*/
static int passeCopie(void) {
    int modifie = 0;
    int i, j;

    for (i = 0; i < qc; i++) {
        if (strcmp(quad[i].oper, "=") != 0) continue;
        if (strcmp(quad[i].op2, "vide") != 0) continue;
        if (quad[i].res[0] != 'T') continue;

        const char *src = quad[i].op1;
        const char *dst = quad[i].res;

        for (j = i + 1; j < qc; j++) {
            if (strcmp(quad[j].res, dst) == 0) break;
            if (strcmp(quad[j].res, src) == 0) break;

            if (strcmp(quad[j].op1, dst) == 0) {
                strncpy(quad[j].op1, src, MAX_FIELD - 1);
                quad[j].op1[MAX_FIELD - 1] = '\0';
                modifie = 1;
            }
            if (strcmp(quad[j].op2, dst) == 0) {
                strncpy(quad[j].op2, src, MAX_FIELD - 1);
                quad[j].op2[MAX_FIELD - 1] = '\0';
                modifie = 1;
            }
        }
    }
    return modifie;
}

/*-----------------------------------------------------------------------------
 * Passe 0b : Simplification algébrique (cours)
 *---------------------------------------------------------------------------*/
static int passeAlgebrique(void) {
    int modifie = 0;
    int i;

    for (i = 0; i < qc; i++) {
        if (!estNombre(quad[i].op2)) continue;

        double b = toDouble(quad[i].op2);
        const char *op = quad[i].oper;

        if (strcmp(op, "*") == 0 && b == 1.0) {
            strcpy(quad[i].oper, "=");
            strcpy(quad[i].op2, "vide");
            modifie = 1;
        } else if (strcmp(op, "*") == 0 && b == 2.0) {
            strcpy(quad[i].oper, "+");
            strcpy(quad[i].op2, quad[i].op1);
            modifie = 1;
        } else if (strcmp(op, "+") == 0 && b == 0.0) {
            strcpy(quad[i].oper, "=");
            strcpy(quad[i].op2, "vide");
            modifie = 1;
        } else if (strcmp(op, "-") == 0 && b == 0.0) {
            strcpy(quad[i].oper, "=");
            strcpy(quad[i].op2, "vide");
            modifie = 1;
        } else if (strcmp(op, "/") == 0 && b == 1.0) {
            strcpy(quad[i].oper, "=");
            strcpy(quad[i].op2, "vide");
            modifie = 1;
        }
    }
    return modifie;
}

static int passeConstantes(void) {
    int modifie = 0;
    for (int i = 0; i < qc; i++) {
        if (strcmp(quad[i].oper, "=") != 0) continue;
        if (strcmp(quad[i].op2, "vide")  != 0) continue;
        if (quad[i].res[0] != 'T') continue;
        if (!estNombre(quad[i].op1)) continue;

        const char *nom = quad[i].res;
        const char *val = quad[i].op1;

        for (int j = i + 1; j < qc; j++) {
            /* Arrêter si le temporaire est réaffecté */
            if (strcmp(quad[j].res, nom) == 0) break;
            if (strcmp(quad[j].op1, nom) == 0) {
                strncpy(quad[j].op1, val, MAX_FIELD-1);
                modifie = 1;
            }
            if (strcmp(quad[j].op2, nom) == 0) {
                strncpy(quad[j].op2, val, MAX_FIELD-1);
                modifie = 1;
            }
        }
    }
    return modifie;
}

/*-----------------------------------------------------------------------------
 * Passe 2 : Constant Folding
 *   Si op1 et op2 sont des nombres → calculer à la compilation
 *---------------------------------------------------------------------------*/
static int passeCalcul(void) {
    int modifie = 0;
    for (int i = 0; i < qc; i++) {
        const char *op = quad[i].oper;
        if (!estNombre(quad[i].op1) || !estNombre(quad[i].op2)) continue;

        double a = toDouble(quad[i].op1);
        double b = toDouble(quad[i].op2);
        double r = 0;
        int calcule = 1;

        if      (strcmp(op, "+") == 0) r = a + b;
        else if (strcmp(op, "-") == 0) r = a - b;
        else if (strcmp(op, "*") == 0) r = a * b;
        else if (strcmp(op, "/") == 0) { if (b != 0) r = a / b; else calcule = 0; }
        else if (strcmp(op, "<")  == 0) r = (a <  b) ? 1 : 0;
        else if (strcmp(op, ">")  == 0) r = (a >  b) ? 1 : 0;
        else if (strcmp(op, "<=") == 0) r = (a <= b) ? 1 : 0;
        else if (strcmp(op, ">=") == 0) r = (a >= b) ? 1 : 0;
        else if (strcmp(op, "==") == 0) r = (a == b) ? 1 : 0;
        else if (strcmp(op, "!=") == 0) r = (a != b) ? 1 : 0;
        else calcule = 0;

        if (calcule) {
            char buf[32];
            doubleVersStr(r, buf, sizeof(buf));
            strcpy(quad[i].oper, "=");
            strcpy(quad[i].op1,  buf);
            strcpy(quad[i].op2,  "vide");
            modifie = 1;
        }
    }
    return modifie;
}

/*-----------------------------------------------------------------------------
 * Passe 3 : Élimination sous-expressions communes
 *   Si deux quads ont même (oper, op1, op2) → le second est un NOP,
 *   et ses utilisations du résultat sont remplacées par celui du premier.
 *---------------------------------------------------------------------------*/
/* Vérifie si un symbole est modifié entre deux indices de quad */
static int symboleModifie(const char *sym, int debut, int fin) {
    int k;
    if (!sym || !sym[0] || strcmp(sym, "vide") == 0) return 0;
    for (k = debut; k < fin && k < qc; k++) {
        if (strcmp(quad[k].res, sym) == 0) return 1;
    }
    return 0;
}

static void passeCSE(void) {
    int i, j, k;

    for (i = 0; i < qc; i++) {
        if (strcmp(quad[i].oper, "=")  == 0) continue;
        if (strcmp(quad[i].oper, "BZ") == 0) continue;
        if (strcmp(quad[i].oper, "BR") == 0) continue;
        if (strcmp(quad[i].oper, "NOP")== 0) continue;
        if (strcmp(quad[i].oper, "IN") == 0) continue;
        if (strcmp(quad[i].oper, "OUT")== 0) continue;
        if (strcmp(quad[i].oper, "TAB=")== 0) continue;
        if (strcmp(quad[i].oper, "=TAB")== 0) continue;

        for (j = i + 1; j < qc; j++) {
            if (strcmp(quad[j].oper, "NOP") == 0) continue;

            if (strcmp(quad[j].oper, quad[i].oper) == 0 &&
                strcmp(quad[j].op1,  quad[i].op1)  == 0 &&
                strcmp(quad[j].op2,  quad[i].op2)  == 0)
            {
                if (symboleModifie(quad[i].op1, i + 1, j)) continue;
                if (symboleModifie(quad[i].op2, i + 1, j)) continue;

                const char *ancien = quad[j].res;
                const char *nouv   = quad[i].res;
                for (k = j + 1; k < qc; k++) {
                    if (strcmp(quad[k].op1, ancien) == 0)
                        strncpy(quad[k].op1, nouv, MAX_FIELD - 1);
                    if (strcmp(quad[k].op2, ancien) == 0)
                        strncpy(quad[k].op2, nouv, MAX_FIELD - 1);
                    if (strcmp(quad[k].res, ancien) == 0) break;
                }
                strcpy(quad[j].oper, "NOP");
                strcpy(quad[j].op1,  "vide");
                strcpy(quad[j].op2,  "vide");
                strcpy(quad[j].res,  "vide");
            }
        }
    }
}

/*-----------------------------------------------------------------------------
 * Passe 4 : Supprimer les NOP et corriger les adresses de saut
 *---------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------
 * Passe 5 : Invariants de boucle (code motion)
 *   Si (op, a, b, T) est dans une boucle et a,b ne sont pas modifiés
 *   dans le corps, l'expression est remontée avant l'entrée de boucle.
 *---------------------------------------------------------------------------*/
/* NOTE : les quatre fonctions ci-dessous implémentent le déplacement
 * d'invariants de boucle. Elles sont conservées pour le rapport mais ne
 * sont plus appelées (voir optimiserQuads). L'attribut "unused" évite les
 * avertissements -Wall/-Wextra "defined but not used". */
__attribute__((unused))
static int estSymbole(const char *s) {
    return s && s[0] && strcmp(s, "vide") != 0 && !estNombre(s);
}

__attribute__((unused))
static int dansEnsemble(const char *sym, char ensemble[][MAX_FIELD], int n) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(ensemble[i], sym) == 0) return 1;
    return 0;
}

__attribute__((unused))
static void ajouterEnsemble(char ensemble[][MAX_FIELD], int *n, const char *sym) {
    if (!estSymbole(sym) || dansEnsemble(sym, ensemble, *n)) return;
    strncpy(ensemble[*n], sym, MAX_FIELD - 1);
    ensemble[*n][MAX_FIELD - 1] = '\0';
    (*n)++;
}

__attribute__((unused))
static int passeInvariantBoucle(void) {
    int i, j, d, modCount, hoisted = 0;
    char modifies[MAX_QUADS][MAX_FIELD];

    for (i = 0; i < qc; i++) {
        if (strcmp(quad[i].oper, "BR") != 0) continue;

        d = atoi(quad[i].op1);
        if (d < 0 || d >= i) continue;   /* pas une arête arrière = boucle */

        modCount = 0;
        for (j = d; j <= i; j++) {
            ajouterEnsemble(modifies, &modCount, quad[j].res);
        }

        for (j = d; j <= i; j++) {
            const char *op = quad[j].oper;
            if (strcmp(op, "+") != 0 && strcmp(op, "-") != 0 &&
                strcmp(op, "*") != 0 && strcmp(op, "/") != 0)
                continue;
            if (!estSymbole(quad[j].res) || quad[j].res[0] != 'T') continue;
            if (dansEnsemble(quad[j].op1, modifies, modCount)) continue;
            if (dansEnsemble(quad[j].op2, modifies, modCount)) continue;

            /* Hoist : insérer une copie du calcul avant d */
            if (qc >= MAX_QUADS) return hoisted;
            {
            int k;
            for (k = qc; k > d; k--)
                quad[k] = quad[k - 1];
            quad[d] = quad[j];
            qc++;
            }

            /* Remplacer le calcul interne par une copie depuis le temp hoisté */
            strcpy(quad[j + 1].oper, "=");
            strcpy(quad[j + 1].op1, quad[d].res);
            strcpy(quad[j + 1].op2, "vide");
            /* quad[j+1].res inchangé */

            i++;   /* décalage dû à l'insertion */
            hoisted = 1;
            break; /* une hoisting par boucle (répéter via optimiserQuads) */
        }
    }
    return hoisted;
}

static void compacterNOP(void) {
    int corresp[MAX_QUADS];
    qdr nouveau[MAX_QUADS];
    int nouveauQC = 0;

    for (int i = 0; i < qc; i++) corresp[i] = -1;

    for (int i = 0; i < qc; i++) {
        if (strcmp(quad[i].oper, "NOP") != 0) {
            corresp[i] = nouveauQC;
            nouveau[nouveauQC++] = quad[i];
        }
    }

    /* Corriger les cibles de saut BZ et BR */
    for (int i = 0; i < nouveauQC; i++) {
        if (strcmp(nouveau[i].oper, "BZ") == 0 ||
            strcmp(nouveau[i].oper, "BR") == 0)
        {
            int ancienne = atoi(nouveau[i].op1);
            if (ancienne >= 0 && ancienne < qc && corresp[ancienne] >= 0) {
                sprintf(nouveau[i].op1, "%d", corresp[ancienne]);
            } else if (ancienne >= 0 && ancienne < qc) {
                /* Cible sur un NOP supprimé : sauter au prochain quad valide */
                int k;
                for (k = ancienne; k < qc && corresp[k] < 0; k++) {}
                if (k < qc && corresp[k] >= 0)
                    sprintf(nouveau[i].op1, "%d", corresp[k]);
            }
        }
    }

    memcpy(quad, nouveau, nouveauQC * sizeof(qdr));
    qc = nouveauQC;
}

/*-----------------------------------------------------------------------------
 * optimiserQuads : orchestration des passes
 *---------------------------------------------------------------------------*/
void optimiserQuads(void) {
    int avantOpt = qc;

    /* Propagation + calcul : itère jusqu'à stabilité */
    int iter = 0;
    int change;
    do {
        change  = passeCopie();
        change |= passeConstantes();
        change |= passeCalcul();
        change |= passeAlgebrique();
    } while (change && ++iter < 30);

    /* Élimination sous-expressions communes */
    passeCSE();

    /* Invariants de boucle (code motion) : DÉSACTIVÉ.
     * La fonction passeInvariantBoucle() insère un quadruplet en décalant
     * la table, mais les cibles de saut BZ/BR (stockées comme indices de
     * quad) ne sont pas renumérotées après l'insertion. Cela décale tous
     * les sauts traversant le point d'insertion et corrompt le flot de
     * contrôle. Choix de conception : on conserve les optimisations sûres
     * (propagation, calcul, simplification algébrique, CSE) et on documente
     * cette limitation dans le rapport.
     *
     * {
     *     int inv = 0;
     *     while (passeInvariantBoucle() && ++inv < 20) {}
     * }
     */

    /* Compacter (supprimer NOP) et corriger sauts */
    compacterNOP();

    printf("[Optimisation] %d → %d quadruplet(s).\n\n", avantOpt, qc);
}

/*=============================================================================
 * GÉNÉRATION DE CODE ASSEMBLEUR 8086
 *
 *  Modèle : SMALL  (.MODEL SMALL, .STACK, .DATA, .CODE)
 *  DOS    : INT 21h
 *  Tout est en mots (DW = 2 octets), entier 16 bits signé.
 *  Les réels sont stockés comme entiers (troncature) dans ce modèle.
 *
 *  Chaînes de caractères : output de littéraux en utilisant INT 21h / AH=09h
 *  Entiers : affichage via une routine de conversion en décimal.
 *
 *  Convention quadruplets → ASM :
 *   (=,  src,   vide, dst)  → MOV AX,src  / MOV dst,AX
 *   (+,  a, b,  dst)        → MOV AX,a / ADD AX,b / MOV dst,AX
 *   (-,  a, b,  dst)        → MOV AX,a / SUB AX,b / MOV dst,AX
 *   (*,  a, b,  dst)        → MOV AX,a / IMUL b   / MOV dst,AX
 *   (/,  a, b,  dst)        → MOV AX,a / CWD / IDIV b / MOV dst,AX
 *   (<, >, <=, >=, ==, !=)  → CMP + Jcc + MOV AX,0/1
 *   (AND, OR, NOT, UMINUS)  → AND/OR/NOT/NEG
 *   (BZ, dest, cond, vide)  → MOV AX,[cond] / CMP AX,0 / JE Ldest
 *   (BR, dest, vide, vide)  → JMP Ldest
 *   (IN,  vide, vide, var)  → lecture clavier + conversion ASCII→entier
 *   (OUT, arg,  vide, vide) → affichage
 *   (TAB=,  val, idx, tab)  → MOV BX,idx / SHL BX,1 / MOV tab[BX],val
 *   (=TAB,  tab, idx, tmp)  → MOV BX,idx / SHL BX,1 / MOV AX,tab[BX]
 *   (UMINUS, src, vide, dst)→ NEG
 *   (HALT)                  → INT 21h / AX=4C00h
 *============================================================================*/

static FILE *asmOut;

/* Compteur d'instructions 8086 reellement emises (pour la moyenne) */
static int nbInstr = 0;

/* Liste des mnemoniques 8086 utilises par le generateur */
static const char *MNEMONIQUES[] = {
    "MOV","ADD","SUB","IMUL","IDIV","CWD","CMP","JE","JNE","JL","JG",
    "JLE","JGE","JMP","AND","OR","NOT","NEG","CALL","INT","LEA",
    "PUSH","POP","SHL","XOR","RET","DEC","INC", NULL
};

/* Teste si une ligne ASM est une vraie instruction (et non un label,
 * un commentaire, une directive de segment, etc.). On saute les espaces
 * de tete, puis on compare le premier mot aux mnemoniques connus. */
static int estInstruction(const char *ligne) {
    const char *p = ligne;
    while (*p == ' ' || *p == '\t') p++;   /* sauter l'indentation */
    if (*p == ';' || *p == '\0') return 0;  /* commentaire ou ligne vide */
    int i;
    for (i = 0; MNEMONIQUES[i]; i++) {
        size_t n = strlen(MNEMONIQUES[i]);
        if (strncmp(p, MNEMONIQUES[i], n) == 0 &&
            (p[n] == ' ' || p[n] == '\t' || p[n] == '\0'))
            return 1;
    }
    return 0;
}

/* Écrire une ligne ASM */
static void W(const char *fmt, ...) {
    char ligne[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(ligne, sizeof(ligne), fmt, ap);
    va_end(ap);
    fprintf(asmOut, "%s\n", ligne);
    if (estInstruction(ligne)) nbInstr++;   /* compter si instruction */
}

static int estNum(const char *s) {
    return estNombre(s);
}

static int estVide(const char *s) {
    return !s || strcmp(s, "vide") == 0 || strcmp(s, "") == 0;
}

/* Constante numérique → entier 16 bits pour l'assembleur (pas de décimales) */
static long long constAsm(const char *s) {
    double v = atof(s);
    if (v > 32767.0)  return 32767;
    if (v < -32768.0) return -32768;
    return (long long)(v >= 0 ? v + 0.5 : v - 0.5);
}

/* Charger src dans AX (adressage direct .MODEL SMALL) */
static void chargerAX(const char *src) {
    if (estVide(src)) return;
    if (estNum(src))
        W("    MOV  AX, %lld", constAsm(src));
    else
        W("    MOV  AX, %s", src);
}

/* Charger src dans BX */
static void chargerBX(const char *src) {
    if (estVide(src)) return;
    if (estNum(src))
        W("    MOV  BX, %lld", constAsm(src));
    else
        W("    MOV  BX, %s", src);
}

/* Stocker AX dans dst */
static void stockerAX(const char *dst) {
    if (estVide(dst)) return;
    W("    MOV  %s, AX", dst);
}

/* CR+LF après chaque sortie (INT 21h / AH=09h) */
static void emitNewline(void) {
    W("    LEA  DX, _newline");
    W("    MOV  AH, 09h");
    W("    INT  21h");
}

/* Fin de programme DOS + arrêt emu8086 */
static void emitFinProgramme(void) {
    W("    MOV  AH, 4Ch");
    W("    MOV  AL, 0");
    W("    INT  21h");
    W("    HLT");
}

/* Comparaisons 8086 pures : JL/JG/JE/JNE (pas SETcc 80386+) */
static void emitCmp8086(const char *op, int quadIdx, const char *res) {
    char lblT[32], lblE[32];
    snprintf(lblT, sizeof(lblT), "C%dt", quadIdx);
    snprintf(lblE, sizeof(lblE), "C%de", quadIdx);

    if      (strcmp(op, "<" ) == 0) W("    JL   %s", lblT);
    else if (strcmp(op, ">" ) == 0) W("    JG   %s", lblT);
    else if (strcmp(op, "<=") == 0) W("    JLE  %s", lblT);
    else if (strcmp(op, ">=") == 0) W("    JGE  %s", lblT);
    else if (strcmp(op, "==") == 0) W("    JE   %s", lblT);
    else if (strcmp(op, "!=") == 0) W("    JNE  %s", lblT);

    W("    MOV  AX, 0");
    W("    JMP  %s", lblE);
    W("%s:", lblT);
    W("    MOV  AX, 1");
    W("%s:", lblE);
    stockerAX(res);
}

/* Émettre le segment .DATA */
static void emitDATA(void) {
    W(".DATA");

    /* ---- Variables de la table des symboles ---- */
    for (int i = 0; i < TAILLE_TS; i++) {
        Entree *e = tableSymboles[i];
        while (e) {
            /* Ignorer le nom de programme et les temporaires */
            if (strcmp(e->codeEntite, NAT_PROG) == 0 ||
                strcmp(e->codeEntite, NAT_TEMP) == 0)
            {
                e = e->suivant; continue;
            }
            if (strcmp(e->codeEntite, NAT_TAB) == 0) {
                W("    %-20s DW %d DUP(0)", e->nomEntite, e->taille);
            } else if (strcmp(e->typeEntite, "float") == 0) {
                if (strlen(e->valeur) > 0)
                    W("    %-20s DW %lld", e->nomEntite, constAsm(e->valeur));
                else
                    W("    %-20s DW 0", e->nomEntite);
            } else {
                if (strlen(e->valeur) > 0 && estNombre(e->valeur))
                    W("    %-20s DW %lld", e->nomEntite, constAsm(e->valeur));
                else if (strlen(e->valeur) > 0 && strcmp(e->valeur, "?") == 0)
                    W("    %-20s DW 0", e->nomEntite);
                else
                    W("    %-20s DW 0", e->nomEntite);
            }
            e = e->suivant;
        }
    }

    /* ---- Temporaires ---- */
    W("    ; --- Temporaires ---");
    for (int i = 0; i < tempCpt; i++)
        W("    T%-19d DW 0", i);

    /* ---- Chaînes de sortie (OUT avec littéraux) ---- */
    W("    ; --- Chaines de sortie ---");
    int strIdx = 0;
    for (int i = 0; i < qc; i++) {
        if (strcmp(quad[i].oper, "OUT") == 0 && quad[i].op1[0] == '"') {
            /* Nettoyer les guillemets */
            char buf[MAX_FIELD];
            strncpy(buf, quad[i].op1 + 1, MAX_FIELD-1);
            int len = strlen(buf);
            if (len > 0 && buf[len-1] == '"') buf[len-1] = '\0';
            /* Sauvegarder le label dans quad (op2 = label de la chaîne) */
            char lbl[32];
            snprintf(lbl, 32, "_str%d", strIdx);
            strncpy(quad[i].op2, lbl, MAX_FIELD-1);
            W("    %-20s DB \"%s\", '$'", lbl, buf);
            strIdx++;
        }
    }

    W("    _newline             DB 13, 10, '$'");
    W("    _buf                 DB 7, ?, 7 DUP('$')  ; buffer saisie");
    W("    _numBuf              DB 7 DUP('$')         ; buffer affichage entier");
    W("");
}

/* Routine d'affichage d'un entier (AX) en décimal */
static void emitPrintInt(void) {
    W("; ---- _printInt : affiche AX en décimal signé ----");
    W("_printInt PROC NEAR");
    W("    PUSH BX");
    W("    PUSH CX");
    W("    PUSH DX");
    W("    PUSH DI");
    W("    LEA  DI, _numBuf");
    W("    MOV  CX, 0");
    W("    CMP  AX, 0");
    W("    JGE  _pi_pos");
    W("    MOV  BYTE PTR [DI], '-'");
    W("    INC  DI");
    W("    NEG  AX");
    W("_pi_pos:");
    W("    MOV  BX, 10");
    W("_pi_loop:");
    W("    XOR  DX, DX");
    W("    DIV  BX");
    W("    PUSH DX");
    W("    INC  CX");
    W("    CMP  AX, 0");
    W("    JNE  _pi_loop");
    W("_pi_write:");
    W("    POP  DX");
    W("    ADD  DL, '0'");
    W("    MOV  [DI], DL");
    W("    INC  DI");
    W("    LOOP _pi_write");
    W("    MOV  BYTE PTR [DI], '$'");
    W("    LEA  DX, _numBuf");
    W("    MOV  AH, 09h");
    W("    INT  21h");
    W("    POP  DI");
    W("    POP  DX");
    W("    POP  CX");
    W("    POP  BX");
    W("    RET");
    W("_printInt ENDP");
    W("");
}

/* Routine de saisie d'un entier → AX */
static void emitReadInt(void) {
    W("; ---- _readInt : lit un entier au clavier → AX ----");
    W("_readInt PROC NEAR");
    W("    PUSH BX");
    W("    PUSH CX");
    W("    PUSH DX");
    W("    PUSH SI");
    W("    ; Vider le buffer");
    W("    MOV  BYTE PTR [_buf], 6");
    W("    LEA  DX, _buf");
    W("    MOV  AH, 0Ah");
    W("    INT  21h");
    W("    ; Nouvelle ligne");
    W("    LEA  DX, _newline");
    W("    MOV  AH, 09h");
    W("    INT  21h");
    W("    ; Conversion ASCII -> entier");
    W("    MOV  CL, [_buf+1]");
    W("    XOR  CH, CH");
    W("    LEA  SI, [_buf+2]");
    W("    XOR  AX, AX");
    W("    XOR  BX, BX");
    W("    MOV  BX, 10");
    W("    ; signe");
    W("    MOV  DL, [SI]");
    W("    CMP  DL, '-'");
    W("    JNE  _ri_noNeg");
    W("    INC  SI");
    W("    DEC  CX");
    W("    PUSH CX");
    W("    XOR  AX, AX");
    W("    JMP  _ri_loop");
    W("_ri_noNeg:");
    W("    XOR  AX, AX");
    W("    PUSH CX");
    W("_ri_loop:");
    W("    POP  CX");
    W("    JCXZ _ri_done");
    W("    MOV  DL, [SI]");
    W("    SUB  DL, '0'");
    W("    XOR  DH, DH");
    W("    IMUL BX");
    W("    ADD  AX, DX");
    W("    INC  SI");
    W("    DEC  CX");
    W("    PUSH CX");
    W("    JMP  _ri_loop");
    W("_ri_done:");
    W("    POP  CX");
    W("    ; Vérifier si négatif (regarder si premier char était '-')");
    W("    MOV  DL, [_buf+2]");
    W("    CMP  DL, '-'");
    W("    JNE  _ri_end");
    W("    NEG  AX");
    W("_ri_end:");
    W("    POP  SI");
    W("    POP  DX");
    W("    POP  CX");
    W("    POP  BX");
    W("    RET");
    W("_readInt ENDP");
    W("");
}

/*-----------------------------------------------------------------------------
 * genererCode8086 : traduction complète des quadruplets
 *---------------------------------------------------------------------------*/
void genererCode8086(const char *fichierSortie) {
    asmOut = fopen(fichierSortie, "w");
    if (!asmOut) { perror(fichierSortie); return; }

    W("; ============================================================");
    W("; Code Assembleur 8086 genere par ProLang Compiler");
    W("; USTHB - Faculte Informatique 2025-2026");
    W("; ============================================================");
    W("");
    W(".MODEL SMALL");
    W(".STACK 200h");
    W("");

    /* Segment DATA */
    emitDATA();

    /* Segment CODE */
    W(".CODE");
    W("");
    emitPrintInt();
    emitReadInt();
    W("");
    W("MAIN PROC");
    W("    MOV  AX, @DATA");
    W("    MOV  DS, AX");
    W("");

    /* ---- Traduire chaque quadruplet ---- */
    for (int i = 0; i < qc; i++) {
        qdr *q = &quad[i];
        W("L%d:", i);   /* label de position pour les sauts */

        /* ── Affectation simple ── */
        if (strcmp(q->oper, "=") == 0) {
            chargerAX(q->op1);
            stockerAX(q->res);
        }

        /* ── Addition ── */
        else if (strcmp(q->oper, "+") == 0) {
            chargerAX(q->op1);
            chargerBX(q->op2);
            W("    ADD  AX, BX");
            stockerAX(q->res);
        }

        /* ── Soustraction ── */
        else if (strcmp(q->oper, "-") == 0) {
            chargerAX(q->op1);
            chargerBX(q->op2);
            W("    SUB  AX, BX");
            stockerAX(q->res);
        }

        /* ── Multiplication ── */
        else if (strcmp(q->oper, "*") == 0) {
            chargerAX(q->op1);
            chargerBX(q->op2);
            W("    IMUL BX");
            stockerAX(q->res);
        }

        /* ── Division ── */
        else if (strcmp(q->oper, "/") == 0) {
            chargerAX(q->op1);
            W("    CWD");
            chargerBX(q->op2);
            W("    IDIV BX");
            stockerAX(q->res);
        }

        /* ── Moins unaire ── */
        else if (strcmp(q->oper, "UMINUS") == 0) {
            chargerAX(q->op1);
            W("    NEG  AX");
            stockerAX(q->res);
        }

        /* ── Comparaisons → AX = 0 ou 1 (8086 : CMP + sauts conditionnels) ── */
        else if (strcmp(q->oper,"<" )==0 || strcmp(q->oper,">" )==0 ||
                 strcmp(q->oper,"<=")==0 || strcmp(q->oper,">=")==0 ||
                 strcmp(q->oper,"==")==0 || strcmp(q->oper,"!=")==0)
        {
            chargerAX(q->op1);
            chargerBX(q->op2);
            W("    CMP  AX, BX");
            emitCmp8086(q->oper, i, q->res);
        }

        /* ── BZ : Branch if Zero (condition fausse → saut) ── */
        /* Format : (BZ, dest_num, var_cond, vide) */
        else if (strcmp(q->oper, "BZ") == 0) {
            if (!estVide(q->op2)) {
                chargerAX(q->op2);
            }
            W("    CMP  AX, 0");
            W("    JE   L%s", q->op1);
        }

        /* ── BR : saut inconditionnel ── */
        else if (strcmp(q->oper, "BR") == 0) {
            W("    JMP  L%s", q->op1);
        }

        /* ── Logique AND ── */
        else if (strcmp(q->oper, "AND") == 0) {
            chargerAX(q->op1);
            chargerBX(q->op2);
            W("    AND  AX, BX");
            stockerAX(q->res);
        }

        /* ── Logique OR ── */
        else if (strcmp(q->oper, "OR") == 0) {
            chargerAX(q->op1);
            chargerBX(q->op2);
            W("    OR   AX, BX");
            stockerAX(q->res);
        }

        /* ── Logique NOT (NON) : 1 si opérande = 0 ── */
        else if (strcmp(q->oper, "NOT") == 0) {
            char lblT[32], lblE[32];
            snprintf(lblT, sizeof(lblT), "N%dt", i);
            snprintf(lblE, sizeof(lblE), "N%de", i);
            chargerAX(q->op1);
            W("    CMP  AX, 0");
            W("    JE   %s", lblT);
            W("    MOV  AX, 0");
            W("    JMP  %s", lblE);
            W("%s:", lblT);
            W("    MOV  AX, 1");
            W("%s:", lblE);
            stockerAX(q->res);
        }

        /* ── Affectation tableau : TAB= (val, index, nom_tab) ── */
        else if (strcmp(q->oper, "TAB=") == 0) {
            chargerBX(q->op2);
            W("    SHL  BX, 1");
            chargerAX(q->op1);
            W("    MOV  %s[BX], AX", q->res);
        }

        /* ── Lecture tableau : =TAB (nom_tab, index, tmp) ── */
        else if (strcmp(q->oper, "=TAB") == 0) {
            chargerBX(q->op2);
            W("    SHL  BX, 1");
            W("    MOV  AX, %s[BX]", q->op1);
            stockerAX(q->res);
        }

        /* ── Entrée clavier ── */
        else if (strcmp(q->oper, "IN") == 0) {
            W("    ; --- INPUT -> %s ---", q->res);
            W("    CALL _readInt");
            stockerAX(q->res);
        }

        /* ── Sortie ── */
        else if (strcmp(q->oper, "OUT") == 0) {
            if (q->op1[0] == '"') {
                W("    ; --- OUT chaine ---");
                W("    LEA  DX, %s", q->op2);
                W("    MOV  AH, 09h");
                W("    INT  21h");
            } else {
                W("    ; --- OUT %s ---", q->op1);
                chargerAX(q->op1);
                W("    CALL _printInt");
            }
            emitNewline();
        }

        /* ── HALT : saut vers la fin (terminate DOS) ── */
        else if (strcmp(q->oper, "HALT") == 0) {
            W("    JMP  _fin");
        }

        else {
            W("    ; [?] (%s, %s, %s, %s)",
              q->oper, q->op1, q->op2, q->res);
        }

        W("");
    }

    W("_fin:");
    emitFinProgramme();
    W("MAIN ENDP");
    W("");
    W("END MAIN");

    fclose(asmOut);
    printf("[Assembleur] Code 8086 genere dans : %s\n", fichierSortie);
    printf("[Assembleur] %d instruction(s) 8086 pour %d quadruplet(s).\n",
           nbInstr, qc);
    if (qc > 0)
        printf("[Assembleur] Moyenne : %.2f instruction(s) 8086 par quadruplet.\n",
               (double)nbInstr / qc);
}
