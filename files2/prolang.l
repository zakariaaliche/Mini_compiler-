%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtable.h"
#include "quad.h"               
#include "prolang.tab.h"        /* tokens BISON */

/* Compteurs de position (ligne / colonne) */
int yyline   = 1;
int yycol    = 1;
int prev_col = 1;

#define UPDATE_COL  (prev_col = yycol, yycol += yyleng)
#define NEWLINE     (yyline++, yycol = 1, prev_col = 1)

/* Compteur d'erreurs lexicales */
int lex_errors = 0;

/* Affichage d'une erreur lexicale (format du sujet) */
void lex_error(const char *msg, int line, int col, const char *entity) {
    fprintf(stderr,
        "ERREUR LEXICALE, ligne %d, colonne %d, '%s' : %s\n",
        line, col, entity, msg);
    lex_errors++;
}
%}

/* ======================== DEFINITIONS ======================== */
DIGIT        [0-9]
LETTER       [a-zA-Z]
INT_CONST    {DIGIT}+
FLOAT_CONST  {DIGIT}+"."{DIGIT}+
SIGNED_INT   "("{[+-]}{DIGIT}+")"
SIGNED_FLOAT "("{[+-]}{DIGIT}+"."{DIGIT}+")"
STRING       \"[^\"]*\"
WS           [ \t\r]+

%x COMMENT_ML

%%

/* ======================== COMMENTAIRES ======================== */

"%%" {
    UPDATE_COL;
    int c;
    while ((c = input()) != '\n' && c != EOF);
    if (c == '\n') NEWLINE;
}

"//*" {
    UPDATE_COL;
    BEGIN(COMMENT_ML);
}

<COMMENT_ML>"*//" {
    UPDATE_COL;
    BEGIN(INITIAL);
}
<COMMENT_ML>\n  { NEWLINE; }
<COMMENT_ML>.   { yycol++; }
<COMMENT_ML><<EOF>> {
    lex_error("Commentaire multi-lignes non fermé", yyline, yycol, "//*");
    return 0;
}

/* ======================== MOTS-CLES ======================== */

"BeginProject" { UPDATE_COL; return BEGIN_PROJECT; }
"EndProject"   { UPDATE_COL; return END_PROJECT;   }
"Setup"        { UPDATE_COL; return SETUP;         }
"Run"          { UPDATE_COL; return RUN;           }
"define"       { UPDATE_COL; return DEFINE;        }
"const"        { UPDATE_COL; return CONST_KW;      }
"integer"      { UPDATE_COL; return INTEGER;       }
"float"        { UPDATE_COL; return FLOAT_KW;      }
"if"           { UPDATE_COL; return IF;            }
"then"         { UPDATE_COL; return THEN;          }
"else"         { UPDATE_COL; return ELSE;          }
"endIf"        { UPDATE_COL; return ENDIF;         }
"loop"         { UPDATE_COL; return LOOP;          }
"while"        { UPDATE_COL; return WHILE;         }
"endloop"      { UPDATE_COL; return ENDLOOP;       }
"for"          { UPDATE_COL; return FOR;           }
"to"           { UPDATE_COL; return TO;            }
"endfor"       { UPDATE_COL; return ENDFOR;        }
"out"          { UPDATE_COL; return OUTPUT;        }
"AND"          { UPDATE_COL; return AND;           }
"OR"           { UPDATE_COL; return OR;            }
"NON"          { UPDATE_COL; return NON;           }

/* "in" est ambigu (mot-clé for et input) → géré par le contexte */
"in"           { UPDATE_COL; return IN_KW;         }

/* ======================== OPERATEURS ======================== */

"<-"  { UPDATE_COL; return ASSIGN; }
"+"   { UPDATE_COL; return PLUS;   }
"-"   { UPDATE_COL; return MINUS;  }
"*"   { UPDATE_COL; return TIMES;  }
"/"   { UPDATE_COL; return DIVIDE; }
">="  { UPDATE_COL; return GTE;    }
"<="  { UPDATE_COL; return LTE;    }
"=="  { UPDATE_COL; return EQ;     }
"!="  { UPDATE_COL; return NEQ;    }
">"   { UPDATE_COL; return GT;     }
"<"   { UPDATE_COL; return LT;     }

/* ======================== SEPARATEURS ======================== */

";"  { UPDATE_COL; return SEMICOLON; }
":"  { UPDATE_COL; return COLON;     }
","  { UPDATE_COL; return COMMA;     }
"|"  { UPDATE_COL; return PIPE;      }
"{"  { UPDATE_COL; return LBRACE;    }
"}"  { UPDATE_COL; return RBRACE;    }
"["  { UPDATE_COL; return LBRACKET;  }
"]"  { UPDATE_COL; return RBRACKET;  }
"("  { UPDATE_COL; return LPAREN;    }
")"  { UPDATE_COL; return RPAREN;    }
"="  { UPDATE_COL; return EQUAL;     }

/* ======================== CONSTANTES SIGNEES ======================== */

{SIGNED_FLOAT} {
    UPDATE_COL;
    char buf[64];
    strncpy(buf, yytext+1, yyleng-2);
    buf[yyleng-2] = '\0';
    yylval.fval = atof(buf);
    return FLOAT_LIT;
}

{SIGNED_INT} {
    UPDATE_COL;
    char buf[64];
    strncpy(buf, yytext+1, yyleng-2);
    buf[yyleng-2] = '\0';
    yylval.ival = atoi(buf);
    return INT_LIT;
}

/* ======================== CONSTANTES NUMERIQUES ======================== */

{FLOAT_CONST} {
    UPDATE_COL;
    yylval.fval = atof(yytext);
    return FLOAT_LIT;
}

{INT_CONST} {
    UPDATE_COL;
    yylval.ival = atoi(yytext);
    int v = yylval.ival;
    if (v < -32768 || v > 32767) {
        lex_error("Constante entière hors limites [-32768..32767]",
                  yyline, prev_col, yytext);
    }
    return INT_LIT;
}

/* ======================== CHAINES ======================== */

{STRING} {
    UPDATE_COL;
    char *s = strndup(yytext+1, yyleng-2);
    yylval.sval = s;
    return STRING_LIT;
}

/* ======================== IDENTIFICATEURS ======================== */

[a-zA-Z][a-zA-Z0-9_]* {
    UPDATE_COL;
    int len = yyleng;

    /* Contrainte 1 : longueur max 14 */
    if (len > 14)
        lex_error("Identificateur dépasse 14 caractères",
                  yyline, prev_col, yytext);

    /* Contrainte 2 : ne doit pas finir par '_' */
    if (yytext[len-1] == '_')
        lex_error("Identificateur ne doit pas se terminer par '_'",
                  yyline, prev_col, yytext);

    /* Contrainte 3 : pas de '__' consécutifs */
    for (int i = 0; i < len-1; i++) {
        if (yytext[i] == '_' && yytext[i+1] == '_') {
            lex_error("Identificateur contient des tirets-bas consécutifs '__'",
                      yyline, prev_col, yytext);
            break;
        }
    }

    yylval.sval = strdup(yytext);
    return IDENTIFIER;
}

/* ======================== BLANCS / NEWLINES ======================== */

{WS}  { UPDATE_COL; }
\n    { NEWLINE;    }

/* ======================== CARACTERE ILLEGAL ======================== */

. {
    UPDATE_COL;
    lex_error("Caractère illégal", yyline, prev_col, yytext);
}

%%

int yywrap(void) { return 1; }
