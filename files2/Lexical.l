%{
#include "syn.tab.h"
#include "TS.h"
#include "quad.h"
#include "compat.h"
extern YYSTYPE yylval;
int nb_ligne  = 1;
int nb_col    = 1;
#define MAJ_COL  nb_col += yyleng;
%}

%x COMMENT

lettre      [a-zA-Z]
chiffre     [0-9]
idf         {lettre}({lettre}|{chiffre}|[_])*
cst_entiere [1-9][0-9]*|0
cst_reelle  [0-9]+"."[0-9]+
cst_chaine  \"[^\"]*\"
cst_ent_pos "("[+]{cst_entiere}")"
cst_ent_neg "("["-"]{cst_entiere}")"
cst_reel_pos "("[+]{cst_reelle}")"
cst_reel_neg "("[-]{cst_reelle}")"

%option noyywrap

%%

"%%"[^\n]*          { MAJ_COL; }

"//*"               { MAJ_COL; BEGIN(COMMENT); }
<COMMENT>"*//"      { MAJ_COL; BEGIN(INITIAL); }
<COMMENT>\n         { nb_ligne++; nb_col = 1;  }
<COMMENT>.          { nb_col++;               }

"BeginProject"  { MAJ_COL; return mc_beginproject; }
"beginproject"  { MAJ_COL; return mc_beginproject; }
"EndProject"    { MAJ_COL; return mc_endproject;   }
"endproject"    { MAJ_COL; return mc_endproject;   }
"Setup"         { MAJ_COL; return mc_setup;        }
"setup"         { MAJ_COL; return mc_setup;        }
"Run"           { MAJ_COL; return mc_run;          }
"run"           { MAJ_COL; return mc_run;          }
"define"        { MAJ_COL; return mc_define;       }
"const"         { MAJ_COL; return mc_const;        }

"integer"  { MAJ_COL; yylval.str = strdup(yytext); return mc_integer; }
"float"    { MAJ_COL; yylval.str = strdup(yytext); return mc_float;   }

"if"       { MAJ_COL; return mc_if;      }
"then"     { MAJ_COL; return mc_then;    }
"else"     { MAJ_COL; return mc_else;    }
"endIf"    { MAJ_COL; return mc_endif;   }
"endif"    { MAJ_COL; return mc_endif;   }

"loop"     { MAJ_COL; return mc_loop;    }
"while"    { MAJ_COL; return mc_while;   }
"endloop"  { MAJ_COL; return mc_endloop; }

"for"      { MAJ_COL; return mc_for;     }
"to"       { MAJ_COL; return mc_to;      }
"endfor"   { MAJ_COL; return mc_endfor;  }

"AND"      { MAJ_COL; return mc_and;     }
"OR"       { MAJ_COL; return mc_or;      }
"NON"      { MAJ_COL; return mc_non;     }

"input"    { MAJ_COL; return mc_in;      }
"in"       { MAJ_COL; return mc_in;      }

"out"      { MAJ_COL; return mc_output;  }

"<--"      { MAJ_COL; return op_affect; }
"<-"       { MAJ_COL; return op_affect; }

">="       { MAJ_COL; return op_ge; }
"<="       { MAJ_COL; return op_le; }
"=="       { MAJ_COL; return op_eq; }
"!="       { MAJ_COL; return op_ne; }
">"        { MAJ_COL; return op_gt; }
"<"        { MAJ_COL; return op_lt; }

[:;,\|\(\)\{\}\[\]\+\-\*/=]   { MAJ_COL; return yytext[0]; }

{cst_reel_pos}  {
    MAJ_COL;
    char buf[64];
    int len = yyleng - 3;
    strncpy(buf, yytext+2, len);
    buf[len] = '\0';
    yylval.reel = atof(buf);
    return cst_float;
}
{cst_reel_neg}  {
    MAJ_COL;
    char buf[64];
    int len = yyleng - 2;
    strncpy(buf, yytext+1, len);
    buf[len] = '\0';
    yylval.reel = atof(buf);
    return cst_float;
}
{cst_ent_pos}   {
    MAJ_COL;
    char buf[32];
    int len = yyleng - 3;
    strncpy(buf, yytext+2, len);
    buf[len] = '\0';
    yylval.entier = atoi(buf);
    return cst_int;
}
{cst_ent_neg}   {
    MAJ_COL;
    char buf[32];
    int len = yyleng - 2;
    strncpy(buf, yytext+1, len);
    buf[len] = '\0';
    yylval.entier = atoi(buf);
    return cst_int;
}

{cst_reelle}    { MAJ_COL; yylval.reel    = atof(yytext); return cst_float; }
{cst_entiere}   { MAJ_COL; yylval.entier  = atoi(yytext); return cst_int;   }

{cst_chaine}    { MAJ_COL; yylval.str = strdup(yytext); return cst_chaine; }

{idf}   {
    MAJ_COL;
    if (yyleng > 14) {
        printf("Erreur Lexicale [ligne %d, col %d] : identificateur trop long '%s'\n",
               nb_ligne, nb_col - yyleng, yytext);
    }
    if (yytext[yyleng-1] == '_') {
        printf("Erreur Lexicale [ligne %d, col %d] : identificateur '%s' finit par '_'\n",
               nb_ligne, nb_col - yyleng, yytext);
    }
    {
        int k;
        for (k = 0; k < yyleng-1; k++) {
            if (yytext[k] == '_' && yytext[k+1] == '_') {
                printf("Erreur Lexicale [ligne %d, col %d] : double underscore dans '%s'\n",
                       nb_ligne, nb_col - yyleng, yytext);
                break;
            }
        }
    }
    yylval.str = strdup(yytext);
    return idf;
}

[ \t\r]         { nb_col++;              }
\n              { nb_ligne++; nb_col=1;  }

.   {
    printf("Erreur Lexicale [ligne %d, col %d] : caractere illegal '%s'\n",
           nb_ligne, nb_col, yytext);
    nb_col++;
    return err;
}

%%
