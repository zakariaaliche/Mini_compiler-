

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "quad.h"
#include "symtable.h"

static FILE *out;

/* Écriture d'une ligne ASM */
static void A(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(out, fmt, ap);
    va_end(ap);
    fprintf(out, "\n");
}

static int is_num(const char *s) {
    if (!s || !*s) return 0;
    const char *p = s;
    if (*p == '-' || *p == '+') p++;
    while (*p) { if (!isdigit((unsigned char)*p) && *p != '.') return 0; p++; }
    return p > s;
}

static int is_temp(const char *s) {
    return s && s[0] == 'T' && isdigit((unsigned char)s[1]);
}

static int is_vide(const char *s) {
    return !s || strcmp(s,"vide")==0 || strcmp(s,"")==0;
}

/* Charger un opérande dans AX */
static void load_AX(const char *arg) {
    if (is_vide(arg))  return;
    if (is_num(arg))   A("  MOV  AX, %s", arg);
    else               A("  MOV  AX, [%s]", arg);
}

/* Charger un opérande dans BX */
static void load_BX(const char *arg) {
    if (is_vide(arg))  return;
    if (is_num(arg))   A("  MOV  BX, %s", arg);
    else               A("  MOV  BX, [%s]", arg);
}

/* Stocker AX dans le résultat */
static void store_AX(const char *res) {
    if (is_vide(res)) return;
    A("  MOV  [%s], AX", res);
}

/* ---- Émission du segment DATA ---- */
static void emit_data(void) {
    A("DATA SEGMENT");
    /* Variables et constantes de la table des symboles */
    for (int i = 0; i < TABLE_SIZE; i++) {
        Symbol *s = sym_table[i];
        while (s) {
            if (s->kind == KIND_ARRAY) {
                A("  %-16s DW %d DUP(0)", s->name, s->array_size);
            } else if (s->type == TYPE_FLOAT) {
                if (s->initialized)
                    A("  %-16s DD %f", s->name, s->value.fval);
                else
                    A("  %-16s DD 0.0", s->name);
            } else {
                if (s->initialized)
                    A("  %-16s DW %d", s->name, s->value.ival);
                else
                    A("  %-16s DW 0", s->name);
            }
            s = s->next;
        }
    }
    /* Temporaires */
    for (int i = 0; i < tc; i++)
        A("  T%-15d DW 0", i);
    /* Buffer I/O */
    A("  _buf            DB 20 DUP('$')");
    A("  _nl             DB 0Dh, 0Ah, '$'");
    A("DATA ENDS");
    A("");
}

static void emit_stack(void) {
    A("STACK SEGMENT PARA STACK 'STACK'");
    A("  DB 256 DUP(0)");
    A("STACK ENDS");
    A("");
}


void gen_asm8086(const char *outfile) {
    out = fopen(outfile, "w");
    if (!out) { perror(outfile); return; }

    A("; ===========================================================");
    A("; Code Assembleur 8086 - Compilateur ProLang");
    A("; Généré automatiquement - USTHB 2025/2026");
    A("; ===========================================================");
    A("");
    emit_data();
    emit_stack();

    A("CODE SEGMENT");
    A("  ASSUME CS:CODE, DS:DATA, SS:STACK");
    A("");
    A("MAIN PROC FAR");
    A("  PUSH DS");
    A("  XOR  AX, AX");
    A("  PUSH AX");
    A("  MOV  AX, DATA");
    A("  MOV  DS, AX");
    A("");

    for (int i = 0; i < qc; i++) {
        qdr *q = &quad[i];

        /* ---- LABEL (marqueur) ---- */
        if (strcmp(q->oper, "LABEL") == 0) {
            /* Le label est dans op1 ou res selon la convention */
            const char *lbl = is_vide(q->res) ? q->op1 : q->res;
            A("%s:", lbl);
            continue;
        }

        /* ---- Affectation simple : = ---- */
        if (strcmp(q->oper, "=") == 0) {
            load_AX(q->op1);
            store_AX(q->res);
            continue;
        }

        /* ---- Arithmétique ---- */
        if (strcmp(q->oper, "+") == 0) {
            load_AX(q->op1);
            load_BX(q->op2);
            A("  ADD  AX, BX");
            store_AX(q->res);
            continue;
        }
        if (strcmp(q->oper, "-") == 0) {
            load_AX(q->op1);
            load_BX(q->op2);
            A("  SUB  AX, BX");
            store_AX(q->res);
            continue;
        }
        if (strcmp(q->oper, "*") == 0) {
            load_AX(q->op1);
            load_BX(q->op2);
            A("  IMUL BX");
            store_AX(q->res);
            continue;
        }
        if (strcmp(q->oper, "/") == 0) {
            load_AX(q->op1);
            A("  CWD");
            load_BX(q->op2);
            A("  IDIV BX");
            store_AX(q->res);
            continue;
        }

        /* ---- Moins unaire ---- */
        if (strcmp(q->oper, "UMINUS") == 0) {
            load_AX(q->op1);
            A("  NEG  AX");
            store_AX(q->res);
            continue;
        }

        /* ---- Comparaisons → AX = 0 ou 1 ---- */
        if (strcmp(q->oper,"<")==0 || strcmp(q->oper,">")==0 ||
            strcmp(q->oper,"<=")==0|| strcmp(q->oper,">=")==0 ||
            strcmp(q->oper,"==")==0|| strcmp(q->oper,"!=")==0)
        {
            load_AX(q->op1);
            load_BX(q->op2);
            A("  CMP  AX, BX");
            char lbl_true[32], lbl_end[32];
            snprintf(lbl_true, 32, "CMP_T_%d", i);
            snprintf(lbl_end,  32, "CMP_E_%d", i);
            if      (strcmp(q->oper,"<" )==0) A("  JL   %s", lbl_true);
            else if (strcmp(q->oper,">" )==0) A("  JG   %s", lbl_true);
            else if (strcmp(q->oper,"<=")==0) A("  JLE  %s", lbl_true);
            else if (strcmp(q->oper,">=")==0) A("  JGE  %s", lbl_true);
            else if (strcmp(q->oper,"==")==0) A("  JE   %s", lbl_true);
            else if (strcmp(q->oper,"!=")==0) A("  JNE  %s", lbl_true);
            A("  MOV  AX, 0");
            A("  JMP  %s", lbl_end);
            A("%s:", lbl_true);
            A("  MOV  AX, 1");
            A("%s:", lbl_end);
            store_AX(q->res);
            continue;
        }

        /* ---- BZ : Branch if Zero (condition fausse) ---- */
        /* Format : (BZ, dest, op_cond, vide)              */
        /* du cours : (BZ, num_quad, temp_cond, vide)       */
        if (strcmp(q->oper, "BZ") == 0) {
            /* op2 = variable de condition, op1 = label destination */
            const char *cond_var = q->op2;
            const char *dest     = q->op1;
            if (!is_vide(cond_var)) {
                load_AX(cond_var);
            }
            A("  CMP  AX, 0");
            A("  JE   %s", dest);   /* si condition=0 (faux), sauter */
            continue;
        }

        /* ---- BR : Branch unconditional (goto) ---- */
        /* Format : (BR, dest, vide, vide)            */
        if (strcmp(q->oper, "BR") == 0) {
            A("  JMP  %s", q->op1);
            continue;
        }

        /* ---- Logique ---- */
        if (strcmp(q->oper, "AND") == 0) {
            load_AX(q->op1);
            load_BX(q->op2);
            A("  AND  AX, BX");
            store_AX(q->res);
            continue;
        }
        if (strcmp(q->oper, "OR") == 0) {
            load_AX(q->op1);
            load_BX(q->op2);
            A("  OR   AX, BX");
            store_AX(q->res);
            continue;
        }
        if (strcmp(q->oper, "NOT") == 0) {
            load_AX(q->op1);
            A("  NOT  AX");
            A("  AND  AX, 1");
            store_AX(q->res);
            continue;
        }

        /* ---- Tableau : ARRLOAD / ARRSTORE ---- */
        if (strcmp(q->oper, "ARRLOAD") == 0) {
            load_BX(q->op2);          /* index */
            A("  SHL  BX, 1");        /* ×2 pour DW */
            A("  MOV  AX, [%s + BX]", q->op1);
            store_AX(q->res);
            continue;
        }
        if (strcmp(q->oper, "ARRSTORE") == 0) {
            load_BX(q->op2);
            A("  SHL  BX, 1");
            load_AX(q->op1);
            A("  MOV  [%s + BX], AX", q->res);
            continue;
        }

        /* ---- Entrée / Sortie ---- */
        if (strcmp(q->oper, "IN") == 0) {
            A("  ; --- INPUT -> %s ---", q->res);
            A("  MOV  AH, 0Ah");
            A("  LEA  DX, _buf");
            A("  INT  21h");
            A("  ; (conversion _buf -> entier stocké dans [%s])", q->res);
            continue;
        }
        if (strcmp(q->oper, "OUT") == 0) {
            A("  ; --- OUTPUT %s ---", q->op1);
            load_AX(q->op1);
            A("  ADD  AL, 30h");
            A("  MOV  AH, 02h");
            A("  MOV  DL, AL");
            A("  INT  21h");
            /* Saut de ligne */
            A("  MOV  AH, 09h");
            A("  LEA  DX, _nl");
            A("  INT  21h");
            continue;
        }

        /* ---- HALT / END ---- */
        if (strcmp(q->oper, "HALT") == 0 ||
            strcmp(q->oper, "END")  == 0) {
            A("  ; --- FIN DU PROGRAMME ---");
            break;
        }

        /* ---- Instruction inconnue : commentaire ---- */
        A("  ; [?] (%s, %s, %s, %s)",
          q->oper, q->op1, q->op2, q->res);
    }

    A("");
    A("  ; --- Retour au système DOS ---");
    A("  MOV  AX, 4C00h");
    A("  INT  21h");
    A("MAIN ENDP");
    A("");
    A("CODE ENDS");
    A("END MAIN");

    fclose(out);
    printf("[ASM 8086] Code machine écrit dans '%s'\n", outfile);
}
