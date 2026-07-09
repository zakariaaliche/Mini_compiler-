%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtable.h"
#include "quad.h"

/* ---- Déclarations externes FLEX ---- */
extern int   yylex(void);
extern int   yyline;
extern int   yycol;
extern int   prev_col;
extern int   lex_errors;
extern FILE *yyin;

/* ---- Compteurs d'erreurs ---- */
int syn_errors = 0;
int sem_errors = 0;

/* ---- Fonctions d'erreur ---- */
void yyerror(const char *msg) {
    fprintf(stderr,
        "ERREUR SYNTAXIQUE, ligne %d, colonne %d : %s\n",
        yyline, prev_col, msg);
    syn_errors++;
}

void sem_error(const char *msg, int line, int col, const char *entity) {
    fprintf(stderr,
        "ERREUR SEMANTIQUE, ligne %d, colonne %d, '%s' : %s\n",
        line, col, entity, msg);
    sem_errors++;
}

/* ---- Déclarations anticipées ---- */
void optimize_quads(void);
void gen_asm8086(const char *outfile);

/* ---- Prototypes fonctions locales ---- */
static VarType resolve_type(const char *type_str);

static VarType resolve_type(const char *t) {
    return (strcmp(t,"integer")==0) ? TYPE_INT : TYPE_FLOAT;
}

/*=============================================================
 *  Variables globales pour le backpatch (stratégie du prof)
 *  Similaire à Fin_if / deb_else du cours
 *=============================================================*/
/* Utilisées localement dans chaque règle via des variables C */

%}

/* ======================== UNION ======================== */
%union {
    int   ival;     /* INT_LIT, indices de quads */
    float fval;     /* FLOAT_LIT */
    char *sval;     /* IDENTIFIER, STRING_LIT, type_spec, place expr */
    struct {
        char place[64]; /* nom du temporaire ou variable résultat */
        int  type;      /* VarType : TYPE_INT ou TYPE_FLOAT */
    } expr;
}

/* ======================== TOKENS ======================== */
%token BEGIN_PROJECT END_PROJECT SETUP RUN
%token DEFINE CONST_KW
%token INTEGER FLOAT_KW
%token IF THEN ELSE ENDIF
%token LOOP WHILE ENDLOOP
%token FOR IN_KW TO ENDFOR
%token OUTPUT INPUT
%token AND OR NON
%token ASSIGN
%token PLUS MINUS TIMES DIVIDE
%token GT LT GTE LTE EQ NEQ
%token SEMICOLON COLON COMMA PIPE
%token LBRACE RBRACE LBRACKET RBRACKET LPAREN RPAREN EQUAL

%token <ival>  INT_LIT
%token <fval>  FLOAT_LIT
%token <sval>  STRING_LIT
%token <sval>  IDENTIFIER

/* ======================== TYPES DE REGLES ======================== */
%type <expr>  expression term factor condition
%type <sval>  type_spec
%type <ival>  int_const_val

/* ======================== PRIORITES (ordre croissant) ======================== */
%left OR
%left AND
%right NON
%left LT GT LTE GTE EQ NEQ
%left PLUS MINUS
%left TIMES DIVIDE
%right UMINUS

%start programme

%%

/* ==============================================================
 *  PROGRAMME
 * ============================================================== */

programme
    : BEGIN_PROJECT IDENTIFIER SEMICOLON
      setup_part
      run_part
      END_PROJECT SEMICOLON
      {
          /* Quadruplet de fin */
          quadr("HALT", "vide", "vide", "vide");
          printf("[SYNTAXE] Programme '%s' : analyse terminée.\n", $2);
          free($2);
      }
    | error
      { yyerror("Structure générale du programme incorrecte"); yyerrok; }
    ;

/* ==============================================================
 *  PARTIE SETUP (déclarations)
 * ============================================================== */

setup_part
    : SETUP COLON declarations
    | SETUP COLON               /* déclarations vides */
    ;

declarations
    : declarations declaration
    | declaration
    ;

declaration
    : var_decl
    | const_decl
    | array_decl
    ;

/* ---- Déclaration variable sans initialisation (liste) ----
   Exemple : define a | b | c : integer;
   Note : pour la liste on utilise une règle récursive.
   Chaque identificateur est inséré dans la table des symboles.
*/

/* Variables globales temporaires pour passer le type à id_list */
static char g_type_str[32] = "integer";

var_decl
    : DEFINE id_list COLON type_spec SEMICOLON
      {
          /* Le type est dans $4, mais id_list a déjà tout inséré
             via g_type_str mis à jour dans type_spec */
          free($4);
      }
    | DEFINE IDENTIFIER COLON type_spec EQUAL INT_LIT SEMICOLON
      {
          /* define b : integer = 10; */
          VarType t = resolve_type($4);
          Symbol *s = sym_lookup($2);
          if (s) {
              sem_error("Variable déjà déclarée", yyline, prev_col, $2);
          } else {
              s = sym_insert($2, t, KIND_VAR, yyline);
              if (s) sym_set_int(s, $6);
          }
          /* Quadruplet d'initialisation : (=, valeur, vide, var) */
          char buf[32]; snprintf(buf, 32, "%d", $6);
          quadr("=", buf, "vide", $2);
          free($2); free($4);
      }
    | DEFINE IDENTIFIER COLON type_spec EQUAL FLOAT_LIT SEMICOLON
      {
          /* define moyenne : float = 0.0; */
          VarType t = resolve_type($4);
          Symbol *s = sym_lookup($2);
          if (s) {
              sem_error("Variable déjà déclarée", yyline, prev_col, $2);
          } else {
              s = sym_insert($2, t, KIND_VAR, yyline);
              if (s) sym_set_float(s, $6);
          }
          char buf[32]; snprintf(buf, 32, "%g", $6);
          quadr("=", buf, "vide", $2);
          free($2); free($4);
      }
    ;

/*
 * id_list : liste d'identificateurs séparés par '|'
 * Le type est dans g_type_str (mis par type_spec en avance)
 * NB : la syntaxe "define a | b | c : integer;" implique que
 *      le type apparaît APRES la liste → on insère avec type
 *      inconnu d'abord, puis on corrige; ici on simplifie
 *      en insérant avec le type le plus récent.
 */
id_list
    : id_list PIPE IDENTIFIER
      {
          VarType t = resolve_type(g_type_str);
          Symbol *s = sym_lookup($3);
          if (s) sem_error("Variable déjà déclarée", yyline, prev_col, $3);
          else   sym_insert($3, t, KIND_VAR, yyline);
          free($3);
      }
    | IDENTIFIER
      {
          VarType t = resolve_type(g_type_str);
          Symbol *s = sym_lookup($1);
          if (s) sem_error("Variable déjà déclarée", yyline, prev_col, $1);
          else   sym_insert($1, t, KIND_VAR, yyline);
          free($1);
      }
    ;

/* ---- Déclaration tableau ---- */
array_decl
    : DEFINE IDENTIFIER COLON LBRACKET type_spec SEMICOLON INT_LIT RBRACKET SEMICOLON
      {
          if ($7 <= 0) {
              sem_error("Taille du tableau doit être > 0", yyline, prev_col, $2);
          } else {
              Symbol *s = sym_lookup($2);
              if (s) {
                  sem_error("Tableau déjà déclaré", yyline, prev_col, $2);
              } else {
                  VarType t = resolve_type($5);
                  s = sym_insert($2, t, KIND_ARRAY, yyline);
                  if (s) s->array_size = $7;
              }
          }
          free($2); free($5);
      }
    ;

/* ---- Déclaration constante ---- */
const_decl
    : CONST_KW IDENTIFIER COLON type_spec EQUAL INT_LIT SEMICOLON
      {
          VarType t = resolve_type($4);
          Symbol *s = sym_lookup($2);
          if (s) {
              sem_error("Constante déjà déclarée", yyline, prev_col, $2);
          } else {
              s = sym_insert($2, t, KIND_CONST, yyline);
              if (s) sym_set_int(s, $6);
          }
          char buf[32]; snprintf(buf, 32, "%d", $6);
          quadr("=", buf, "vide", $2);
          free($2); free($4);
      }
    | CONST_KW IDENTIFIER COLON type_spec EQUAL FLOAT_LIT SEMICOLON
      {
          VarType t = resolve_type($4);
          Symbol *s = sym_lookup($2);
          if (s) {
              sem_error("Constante déjà déclarée", yyline, prev_col, $2);
          } else {
              s = sym_insert($2, t, KIND_CONST, yyline);
              if (s) sym_set_float(s, $6);
          }
          char buf[32]; snprintf(buf, 32, "%g", $6);
          quadr("=", buf, "vide", $2);
          free($2); free($4);
      }
    ;

/* ---- Type ---- */
type_spec
    : INTEGER  { $$ = strdup("integer"); strncpy(g_type_str,"integer",31); }
    | FLOAT_KW { $$ = strdup("float");   strncpy(g_type_str,"float",31);   }
    ;

/* ==============================================================
 *  PARTIE RUN (instructions)
 * ============================================================== */

run_part
    : RUN COLON LBRACE instruction_list RBRACE
    | RUN COLON LBRACE RBRACE
    ;

instruction_list
    : instruction_list instruction
    | instruction
    ;

instruction
    : affectation
    | condition_inst
    | loop_while_inst
    | for_inst
    | input_inst
    | output_inst
    | error SEMICOLON
      { yyerror("Instruction incorrecte"); yyerrok; }
    ;

/* ==============================================================
 *  AFFECTATION
 *  Quadruplet : (=, expr.place, vide, variable)
 * ============================================================== */

affectation
    : IDENTIFIER ASSIGN expression SEMICOLON
      {
          Symbol *s = sym_lookup($1);
          if (!s) {
              sem_error("Variable non déclarée", yyline, prev_col, $1);
          } else if (s->kind == KIND_CONST) {
              sem_error("Affectation à une constante interdite",
                        yyline, prev_col, $1);
          } else {
              /* Vérification de type */
              VarType et = (VarType)$3.type;
              if (s->type == TYPE_INT && et == TYPE_FLOAT) {
                  fprintf(stderr,
                      "AVERTISSEMENT SEMANTIQUE, ligne %d, colonne %d,"
                      " '%s' : affectation float -> integer (troncature)\n",
                      yyline, prev_col, $1);
              }
          }
          /* (=, result_expr, vide, variable) */
          quadr("=", $3.place, "vide", $1);
          free($1);
      }

    /* Affectation tableau : arr[i] <- expr */
    | IDENTIFIER LBRACKET expression RBRACKET ASSIGN expression SEMICOLON
      {
          Symbol *s = sym_lookup($1);
          if (!s) {
              sem_error("Tableau non déclaré", yyline, prev_col, $1);
          } else if (s->kind != KIND_ARRAY) {
              sem_error("Identificateur n'est pas un tableau",
                        yyline, prev_col, $1);
          }
          /* (ARRSTORE, valeur, index, nom_tableau) */
          quadr("ARRSTORE", $6.place, $3.place, $1);
          free($1);
      }
    ;

/* ==============================================================
 *  CONDITION IF / ELSE
 *
 *  Stratégie du prof (BZ + updateQuad) :
 *
 *  Grammaire découpée en sous-règles A, B pour contrôler
 *  précisément quand les quadruplets sont émis (LALR).
 *
 *  Schéma de quadruplets (comme le cours) :
 *    R1 (A) : BZ émis avec destination inconnue "?"
 *    R2 (B) : BR émis pour sauter le else, BZ patché vers ici
 *    R3     : BR patché vers ici (fin du if-else)
 *
 *  Résultat :
 *    N   : (BZ,  L_else, T_cond, vide)  ← R1
 *    N+1 : corps du then
 *    M   : (BR,  L_fin,  vide,   vide)  ← R2
 *    L_else: corps du else
 *    L_fin:
 * ============================================================== */

/*
 * condition_inst → inst_if_B mc_else inst_else ENDIF SEMICOLON
 *                  ↑ R3
 * inst_if_B      → inst_if_A corps_then
 *                  ↑ R2
 * inst_if_A      → IF LPAREN condition RPAREN THEN COLON LBRACE
 *                  ↑ R1
 */

/* R1 : après avoir reconnu la condition → émettre BZ */
inst_if_A
    : IF LPAREN condition RPAREN THEN COLON LBRACE
      {
          /* Mémoriser la position du BZ → sera patché en R2 */
          $<ival>$ = nextQuad();  /* indice du BZ à venir */
          /*
           * (BZ, "?", T_cond, vide)
           * op1 = destination (inconnue pour l'instant)
           * op2 = variable de condition
           */
          quadr("BZ", "?", $3.place, "vide");
      }
    ;

/* R2 : après le corps du then → émettre BR, patcher BZ */
inst_if_B
    : inst_if_A instruction_list RBRACE
      {
          /* Position du BZ émis en R1 */
          int pos_bz = $<ival>1;

          /* Mémoriser la position du BR → sera patché en R3 */
          $<ival>$ = nextQuad();

          /* Émettre le BR inconditionnel (saut vers fin) */
          quadr("BR", "?", "vide", "vide");

          /* Patcher le BZ : destination = quad courant (début else) */
          char tmp[20];
          snprintf(tmp, 20, "%d", nextQuad());
          updateQuad(pos_bz, 1, tmp);  /* colonne 1 = op1 (destination) */
      }
    ;

/* R3 : après le else → patcher le BR */
condition_inst
    : inst_if_B ELSE LBRACE instruction_list RBRACE ENDIF SEMICOLON
      {
          /* Position du BR émis en R2 */
          int pos_br = $<ival>1;

          /* Patcher le BR : destination = quad courant (après else) */
          char tmp[20];
          snprintf(tmp, 20, "%d", nextQuad());
          updateQuad(pos_br, 1, tmp);  /* colonne 1 = op1 (destination) */
      }

    /* if sans else */
    | inst_if_B ENDIF SEMICOLON
      {
          int pos_br = $<ival>1;
          char tmp[20];
          snprintf(tmp, 20, "%d", nextQuad());
          updateQuad(pos_br, 1, tmp);
      }
    ;

/* ==============================================================
 *  BOUCLE WHILE
 *
 *  Stratégie (BZ + BR + updateQuad) :
 *
 *    N_debut : (LABEL, L_deb, vide, vide)   ← marqueur début
 *    N_bz    : (BZ, "?", T_cond, vide)      ← sortie si faux
 *    ...corps...
 *    N_br    : (BR, N_debut, vide, vide)    ← retour début
 *    N_fin   : ← BZ patché ici
 * ============================================================== */

/* Sous-règle W1 : émettre label début + évaluer condition + BZ */
inst_while_A
    : LOOP WHILE LPAREN
      {
          /* Label de début de boucle */
          char *lbl = newLabel();
          quadr("LABEL", lbl, "vide", "vide");
          /* Mémoriser le numéro du quad LABEL pour le BR de retour */
          $<ival>$ = nextQuad() - 1;  /* indice du LABEL vient d'être émis */
      }
      condition RPAREN LBRACE
      {
          /* Mémoriser indice du BZ */
          int pos_label = $<ival>4;
          $<ival>$ = nextQuad();  /* indice du BZ */
          quadr("BZ", "?", $5.place, "vide");
          /* Transmettre aussi l'indice du LABEL pour le BR */
          $<ival>8 = pos_label;
      }
    ;

loop_while_inst
    : inst_while_A instruction_list RBRACE ENDLOOP SEMICOLON
      {
          int pos_bz    = $<ival>1;    /* indice du BZ */
          int pos_label = $<ival>8;    /* indice du LABEL de début */

          /* Retrouver le nom du label de début */
          char br_dest[20];
          snprintf(br_dest, 20, "%s", quad[pos_label].op1);

          /* Émettre le BR de retour vers le début */
          quadr("BR", br_dest, "vide", "vide");

          /* Patcher le BZ : destination = quad courant (après boucle) */
          char tmp[20];
          snprintf(tmp, 20, "%d", nextQuad());
          updateQuad(pos_bz, 1, tmp);
      }
    ;

/* ==============================================================
 *  BOUCLE FOR
 *
 *  for i in val_init to val_limit { ... } endfor;
 *
 *  Quadruplets :
 *    (=,  val_init, vide, i)          ← initialisation
 *    LABEL L_deb                      ← début boucle
 *    (<=, i, val_limit, T_cond)       ← condition
 *    (BZ, "?", T_cond, vide)          ← sortie si faux
 *    ...corps...
 *    (+, i, 1, T_inc)                 ← incrément
 *    (=, T_inc, vide, i)              ← mise à jour i
 *    (BR, L_deb, vide, vide)          ← retour début
 *    ← BZ patché ici
 * ============================================================== */

for_inst
    : FOR IDENTIFIER IN_KW int_const_val TO int_const_val
      {
          /* Insérer/vérifier la variable de boucle */
          Symbol *s = sym_lookup($2);
          if (!s) s = sym_insert($2, TYPE_INT, KIND_VAR, yyline);

          /* (=, val_init, vide, i) */
          char buf_init[32]; snprintf(buf_init, 32, "%d", $4);
          quadr("=", buf_init, "vide", $2);

          /* Label début boucle */
          char *lbl = newLabel();
          quadr("LABEL", lbl, "vide", "vide");
          int pos_label = nextQuad() - 1;

          /* Condition : i <= val_limit */
          char buf_lim[32]; snprintf(buf_lim, 32, "%d", $6);
          char *t_cond = newTemp();
          quadr("<=", $2, buf_lim, t_cond);

          /* BZ de sortie */
          int pos_bz = nextQuad();
          quadr("BZ", "?", t_cond, "vide");

          /* Transmettre les indices et le nom de variable */
          $<ival>$ = pos_bz;
          /* On stocke pos_label et le nom dans des globaux temporaires */
          /* (astuce BISON : on utilise des variables C locales via $<ival>) */
      }
      LBRACE instruction_list RBRACE ENDFOR SEMICOLON
      {
          int pos_bz = $<ival>7;

          /* Incrément : i = i + 1 */
          char *t_inc = newTemp();
          quadr("+", $2, "1", t_inc);
          quadr("=", t_inc, "vide", $2);

          /* BR retour : chercher le label via la table */
          /* Le label du FOR est le dernier L émis avant le BZ */
          /* On retrouve le quad LABEL juste avant pos_bz - 2 */
          /* (LABEL est à pos_bz-2, condition à pos_bz-1) */
          int pos_label_quad = pos_bz - 2;
          char br_dest[20];
          strncpy(br_dest, quad[pos_label_quad].op1, 19);
          quadr("BR", br_dest, "vide", "vide");

          /* Patcher le BZ */
          char tmp[20];
          snprintf(tmp, 20, "%d", nextQuad());
          updateQuad(pos_bz, 1, tmp);

          free($2);
      }
    ;

int_const_val
    : INT_LIT   { $$ = $1; }
    | IDENTIFIER
      {
          Symbol *s = sym_lookup($1);
          if (!s) { sem_error("Constante non déclarée", yyline, prev_col, $1); $$ = 0; }
          else    $$ = s->value.ival;
          free($1);
      }
    ;

/* ==============================================================
 *  ENTREE / SORTIE
 *  (IN, vide, vide, variable) et (OUT, expr.place, vide, vide)
 * ============================================================== */

input_inst
    : IN_KW LPAREN IDENTIFIER RPAREN SEMICOLON
      {
          Symbol *s = sym_lookup($3);
          if (!s) sem_error("Variable non déclarée", yyline, prev_col, $3);
          /* (IN, vide, vide, variable) */
          quadr("IN", "vide", "vide", $3);
          free($3);
      }
    ;

output_inst
    : OUTPUT LPAREN out_arg_list RPAREN SEMICOLON
    ;

out_arg_list
    : out_arg_list COMMA out_arg
    | out_arg
    ;

out_arg
    : STRING_LIT
      {
          /* (OUT, "chaine", vide, vide) */
          quadr("OUT", $1, "vide", "vide");
          free($1);
      }
    | IDENTIFIER
      {
          Symbol *s = sym_lookup($1);
          if (!s) sem_error("Variable non déclarée", yyline, prev_col, $1);
          quadr("OUT", $1, "vide", "vide");
          free($1);
      }
    | expression
      {
          quadr("OUT", $1.place, "vide", "vide");
      }
    ;

/* ==============================================================
 *  CONDITIONS (retournent un temporaire 0/1)
 * ============================================================== */

condition
    : expression GT expression
      {
          char *t = newTemp();
          quadr(">", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | expression LT expression
      {
          char *t = newTemp();
          quadr("<", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | expression GTE expression
      {
          char *t = newTemp();
          quadr(">=", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | expression LTE expression
      {
          char *t = newTemp();
          quadr("<=", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | expression EQ expression
      {
          char *t = newTemp();
          quadr("==", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | expression NEQ expression
      {
          char *t = newTemp();
          quadr("!=", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | LPAREN condition AND condition RPAREN
      {
          char *t = newTemp();
          quadr("AND", $2.place, $4.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | LPAREN condition OR condition RPAREN
      {
          char *t = newTemp();
          quadr("OR", $2.place, $4.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | NON LPAREN condition RPAREN
      {
          char *t = newTemp();
          quadr("NOT", $3.place, "vide", t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    ;

/* ==============================================================
 *  EXPRESSIONS ARITHMETIQUES
 * ============================================================== */

expression
    : expression PLUS term
      {
          char *t = newTemp();
          quadr("+", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = ($1.type==TYPE_FLOAT||$3.type==TYPE_FLOAT)
                    ? TYPE_FLOAT : TYPE_INT;
      }
    | expression MINUS term
      {
          char *t = newTemp();
          quadr("-", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = ($1.type==TYPE_FLOAT||$3.type==TYPE_FLOAT)
                    ? TYPE_FLOAT : TYPE_INT;
      }
    | term
      { $$ = $1; }
    ;

term
    : term TIMES factor
      {
          char *t = newTemp();
          quadr("*", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = ($1.type==TYPE_FLOAT||$3.type==TYPE_FLOAT)
                    ? TYPE_FLOAT : TYPE_INT;
      }
    | term DIVIDE factor
      {
          char *t = newTemp();
          quadr("/", $1.place, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_FLOAT;
      }
    | factor
      { $$ = $1; }
    ;

factor
    : INT_LIT
      {
          char buf[32]; snprintf(buf, 32, "%d", $1);
          char *t = newTemp();
          quadr("=", buf, "vide", t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_INT;
      }
    | FLOAT_LIT
      {
          char buf[32]; snprintf(buf, 32, "%g", $1);
          char *t = newTemp();
          quadr("=", buf, "vide", t);
          snprintf($$.place, 64, "%s", t);
          $$.type = TYPE_FLOAT;
      }
    | IDENTIFIER
      {
          Symbol *s = sym_lookup($1);
          if (!s) {
              sem_error("Variable/Constante non déclarée",
                        yyline, prev_col, $1);
              snprintf($$.place, 64, "%s", $1);
              $$.type = TYPE_INT;
          } else {
              snprintf($$.place, 64, "%s", $1);
              $$.type = s->type;
          }
          free($1);
      }
    | IDENTIFIER LBRACKET expression RBRACKET
      {
          Symbol *s = sym_lookup($1);
          if (!s)
              sem_error("Tableau non déclaré", yyline, prev_col, $1);
          else if (s->kind != KIND_ARRAY)
              sem_error("Identificateur n'est pas un tableau",
                        yyline, prev_col, $1);
          char *t = newTemp();
          quadr("ARRLOAD", $1, $3.place, t);
          snprintf($$.place, 64, "%s", t);
          $$.type = s ? s->type : TYPE_INT;
          free($1);
      }
    | LPAREN expression RPAREN
      { $$ = $2; }
    | MINUS factor %prec UMINUS
      {
          char *t = newTemp();
          quadr("UMINUS", $2.place, "vide", t);
          snprintf($$.place, 64, "%s", t);
          $$.type = $2.type;
      }
    ;

%%

/* ==============================================================
 *  MAIN – Orchestration de toutes les phases
 * ============================================================== */
int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <fichier.prolang>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) { perror(argv[1]); return 1; }

    printf("=======================================================\n");
    printf("  Compilateur ProLang – USTHB 2025/2026\n");
    printf("  Fichier : %s\n", argv[1]);
    printf("=======================================================\n\n");

    /* Phase 1+2+3 : Analyse lex + syn + sem + génération quads */
    int parse_result = yyparse();
    fclose(yyin);

    /* Affichage table des symboles */
    sym_print_all();

    /* Affichage quadruplets bruts (comme afficher_qdr() du cours) */
    printf("=== Code intermédiaire BRUT ===\n");
    afficher_qdr();

    /* Phase 5 : Optimisation */
    optimize_quads();

    /* Affichage quadruplets optimisés */
    printf("=== Code intermédiaire OPTIMISÉ ===\n");
    afficher_qdr();

    /* Phase 6 : Génération code machine 8086 */
    gen_asm8086("output.asm");

    /* Bilan final */
    printf("\n=======================================================\n");
    printf("  BILAN DE COMPILATION\n");
    printf("  Erreurs lexicales   : %d\n", lex_errors);
    printf("  Erreurs syntaxiques : %d\n", syn_errors);
    printf("  Erreurs sémantiques : %d\n", sem_errors);
    int total = lex_errors + syn_errors + sem_errors;
    if (total == 0)
        printf("  ✓ Compilation réussie sans erreur.\n");
    else
        printf("  ✗ Compilation avec %d erreur(s).\n", total);
    printf("=======================================================\n");

    sym_free_all();
    return parse_result || total;
}
