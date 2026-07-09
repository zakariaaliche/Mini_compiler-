#ifndef SYMTABLE_H
#define SYMTABLE_H



#define TABLE_SIZE  211   /* nombre de buckets (nombre premier) */
#define MAX_NAME    15    /* longueur max d'un identificateur ProLang */

typedef enum { TYPE_INT, TYPE_FLOAT, TYPE_UNKNOWN } VarType;
typedef enum { KIND_VAR, KIND_CONST, KIND_ARRAY }   VarKind;

typedef struct Symbol {
    char         name[MAX_NAME];
    VarType      type;
    VarKind      kind;
    int          initialized;
    union {
        int   ival;
        float fval;
    } value;
    int          array_size;
    int          line_declared;
    struct Symbol *next;         /* chaînage collision */
} Symbol;

extern Symbol *sym_table[TABLE_SIZE];

unsigned int  hash(const char *name);
Symbol       *sym_lookup(const char *name);
Symbol       *sym_insert(const char *name, VarType type,
                          VarKind kind, int line);
void          sym_set_int(Symbol *s, int val);
void          sym_set_float(Symbol *s, float val);
void          sym_print_all(void);
void          sym_free_all(void);

#endif
