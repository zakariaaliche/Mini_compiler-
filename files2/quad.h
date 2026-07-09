#ifndef QUAD_H
#define QUAD_H

/*=============================================================================
 * QUADRUPLETS - Génération du Code Intermédiaire
 * ProLang Compiler - Faculté Informatique USTHB 2025-2026
 *
 *  Structure : (Opérateur, Opérande1, Opérande2, Résultat)
 *============================================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUADS   5000
#define MAX_FIELD   100

/* Structure d'un quadruplet (convention du cours) */
typedef struct {
    char oper[MAX_FIELD];
    char op1[MAX_FIELD];
    char op2[MAX_FIELD];
    char res[MAX_FIELD];
} qdr;

extern qdr quad[MAX_QUADS];
extern int   qc;
extern int   tempCpt;

void    initQuads(void);
void    quadr(const char *opr, const char *op1, const char *op2, const char *res);
void    updateQuad(int num_quad, int colon_quad, const char *val);
int     nextQuad(void);
char   *nouvTemp(void);
char   *intToStr(int n);
void    afficher_qdr(void);
void    optimiserQuads(void);
void    genererCode8086(const char *fichierSortie);

#endif /* QUAD_H */
