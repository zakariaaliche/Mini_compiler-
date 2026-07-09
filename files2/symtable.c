

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtable.h"

Symbol *sym_table[TABLE_SIZE] = {NULL};

/* ---- Fonction de hachage djb2 ---- */
unsigned int hash(const char *name) {
    unsigned int h = 5381;
    int c;
    while ((c = (unsigned char)*name++))
        h = ((h << 5) + h) + c;   /* h * 33 + c */
    return h % TABLE_SIZE;
}

/* ---- Recherche ---- */
Symbol *sym_lookup(const char *name) {
    unsigned int idx = hash(name);
    Symbol *s = sym_table[idx];
    while (s) {
        if (strcmp(s->name, name) == 0) return s;
        s = s->next;
    }
    return NULL;
}

/* ---- Insertion ---- */
Symbol *sym_insert(const char *name, VarType type,
                   VarKind kind, int line)
{
    if (sym_lookup(name)) return NULL; /* déjà déclaré */
    Symbol *s = (Symbol *)calloc(1, sizeof(Symbol));
    if (!s) { perror("calloc"); exit(1); }
    strncpy(s->name, name, MAX_NAME - 1);
    s->type          = type;
    s->kind          = kind;
    s->initialized   = 0;
    s->array_size    = 0;
    s->line_declared = line;
    unsigned int idx = hash(name);
    s->next          = sym_table[idx];
    sym_table[idx]   = s;
    return s;
}

void sym_set_int(Symbol *s, int val) {
    if (!s) return;
    s->value.ival  = val;
    s->initialized = 1;
}

void sym_set_float(Symbol *s, float val) {
    if (!s) return;
    s->value.fval  = val;
    s->initialized = 1;
}

static const char *type_str(VarType t) {
    switch (t) {
        case TYPE_INT:   return "integer";
        case TYPE_FLOAT: return "float";
        default:         return "unknown";
    }
}

static const char *kind_str(VarKind k) {
    switch (k) {
        case KIND_VAR:   return "variable";
        case KIND_CONST: return "constante";
        case KIND_ARRAY: return "tableau";
        default:         return "?";
    }
}

void sym_print_all(void) {
    printf("\n============= TABLE DES SYMBOLES =============\n");
    printf("%-16s %-8s %-10s %-5s %-10s %s\n",
           "Nom","Type","Nature","Init","Valeur","Ligne");
    printf("%-16s %-8s %-10s %-5s %-10s %s\n",
           "---","----","------","----","------","-----");
    for (int i = 0; i < TABLE_SIZE; i++) {
        Symbol *s = sym_table[i];
        while (s) {
            char val_buf[32] = "-";
            if (s->initialized) {
                if (s->type == TYPE_INT)
                    snprintf(val_buf, 32, "%d", s->value.ival);
                else
                    snprintf(val_buf, 32, "%.4f", s->value.fval);
            }
            if (s->kind == KIND_ARRAY)
                snprintf(val_buf, 32, "[%d]", s->array_size);
            printf("%-16s %-8s %-10s %-5s %-10s %d\n",
                   s->name, type_str(s->type), kind_str(s->kind),
                   s->initialized ? "oui" : "non",
                   val_buf, s->line_declared);
            s = s->next;
        }
    }
    printf("==============================================\n\n");
}

void sym_free_all(void) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Symbol *s = sym_table[i];
        while (s) {
            Symbol *tmp = s->next;
            free(s);
            s = tmp;
        }
        sym_table[i] = NULL;
    }
}
