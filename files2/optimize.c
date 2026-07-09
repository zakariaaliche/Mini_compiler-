

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "quad.h"

/* ---- Vérifie si une chaîne est un nombre ---- */
static int is_number(const char *s) {
    if (!s || !*s) return 0;
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    int has_digit = 0, has_dot = 0;
    while (*p) {
        if (isdigit((unsigned char)*p)) { has_digit = 1; p++; }
        else if (*p == '.' && !has_dot)  { has_dot   = 1; p++; }
        else return 0;
    }
    return has_digit;
}

static double to_num(const char *s) { return atof(s); }

static void num_to_str(double v, char *buf, int sz) {
    if (v == (long long)v)
        snprintf(buf, sz, "%lld", (long long)v);
    else
        snprintf(buf, sz, "%g", v);
}

/* Tableau de marquage des quads morts */
static int dead[MAX_QUAD] = {0};

/*------------------------------------------------------------
 * Passe 1 : Constant Folding
 *   Si op1 et op2 sont des constantes numériques,
 *   on calcule le résultat à la compilation.
 *------------------------------------------------------------*/
static int fold_pass(void) {
    int changed = 0;
    for (int i = 0; i < qc; i++) {
        if (dead[i]) continue;
        qdr *q = &quad[i];

        /* Opérations binaires arithmétiques */
        if ((strcmp(q->oper,"+") == 0 || strcmp(q->oper,"-") == 0 ||
             strcmp(q->oper,"*") == 0 || strcmp(q->oper,"/") == 0) &&
             is_number(q->op1) && is_number(q->op2))
        {
            double a = to_num(q->op1), b = to_num(q->op2), r = 0;
            if      (q->oper[0] == '+') r = a + b;
            else if (q->oper[0] == '-') r = a - b;
            else if (q->oper[0] == '*') r = a * b;
            else if (q->oper[0] == '/' && b != 0) r = a / b;
            else continue; /* division par zéro : on laisse */

            char buf[32];
            num_to_str(r, buf, sizeof(buf));
            /* Transformer en affectation directe */
            strcpy(q->oper, "=");
            strcpy(q->op1,  buf);
            strcpy(q->op2,  "vide");
            changed = 1;
        }

        /* Moins unaire sur constante */
        if (strcmp(q->oper, "UMINUS") == 0 && is_number(q->op1)) {
            double a = to_num(q->op1);
            char buf[32];
            num_to_str(-a, buf, sizeof(buf));
            strcpy(q->oper, "=");
            strcpy(q->op1,  buf);
            strcpy(q->op2,  "vide");
            changed = 1;
        }
    }
    return changed;
}

/*------------------------------------------------------------
 * Passe 2 : Dead Code Elimination
 *   Un temporaire Tx affecté mais jamais utilisé → mort
 *------------------------------------------------------------*/
static void dce_pass(void) {
    for (int i = 0; i < qc; i++) {
        if (dead[i]) continue;
        qdr *q = &quad[i];
        /* Seules les affectations simples "=" vers un temporaire */
        if (strcmp(q->oper, "=") != 0) continue;
        if (q->res[0] != 'T') continue;

        int used = 0;
        for (int j = i + 1; j < qc; j++) {
            if (dead[j]) continue;
            if (strcmp(quad[j].op1, q->res) == 0 ||
                strcmp(quad[j].op2, q->res) == 0) {
                used = 1; break;
            }
        }
        if (!used) dead[i] = 1;
    }
}

/*------------------------------------------------------------
 * optimize_quads : lance les deux passes et compacte
 *------------------------------------------------------------*/
void optimize_quads(void) {
    /* Constant folding : itère jusqu'à stabilité */
    int iter = 0;
    while (fold_pass() && iter++ < 20);

    /* Dead code elimination */
    dce_pass();

    /* Compacter : supprimer les quads morts */
    int new_count = 0;
    qdr new_list[MAX_QUAD];
    for (int i = 0; i < qc; i++) {
        if (!dead[i])
            new_list[new_count++] = quad[i];
    }
    memcpy(quad, new_list, new_count * sizeof(qdr));
    qc = new_count;
    memset(dead, 0, sizeof(dead));

    printf("[Optimisation] %d quadruplet(s) après optimisation.\n\n", qc);
}
