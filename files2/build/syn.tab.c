/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 19 "syn.y"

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


#line 130 "build/syn.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "syn.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_mc_beginproject = 3,            /* mc_beginproject  */
  YYSYMBOL_mc_endproject = 4,              /* mc_endproject  */
  YYSYMBOL_mc_setup = 5,                   /* mc_setup  */
  YYSYMBOL_mc_run = 6,                     /* mc_run  */
  YYSYMBOL_mc_define = 7,                  /* mc_define  */
  YYSYMBOL_mc_const = 8,                   /* mc_const  */
  YYSYMBOL_mc_if = 9,                      /* mc_if  */
  YYSYMBOL_mc_then = 10,                   /* mc_then  */
  YYSYMBOL_mc_else = 11,                   /* mc_else  */
  YYSYMBOL_mc_endif = 12,                  /* mc_endif  */
  YYSYMBOL_mc_loop = 13,                   /* mc_loop  */
  YYSYMBOL_mc_while = 14,                  /* mc_while  */
  YYSYMBOL_mc_endloop = 15,                /* mc_endloop  */
  YYSYMBOL_mc_for = 16,                    /* mc_for  */
  YYSYMBOL_mc_in = 17,                     /* mc_in  */
  YYSYMBOL_mc_to = 18,                     /* mc_to  */
  YYSYMBOL_mc_endfor = 19,                 /* mc_endfor  */
  YYSYMBOL_mc_and = 20,                    /* mc_and  */
  YYSYMBOL_mc_or = 21,                     /* mc_or  */
  YYSYMBOL_mc_non = 22,                    /* mc_non  */
  YYSYMBOL_mc_input = 23,                  /* mc_input  */
  YYSYMBOL_mc_output = 24,                 /* mc_output  */
  YYSYMBOL_op_affect = 25,                 /* op_affect  */
  YYSYMBOL_op_ge = 26,                     /* op_ge  */
  YYSYMBOL_op_le = 27,                     /* op_le  */
  YYSYMBOL_op_eq = 28,                     /* op_eq  */
  YYSYMBOL_op_ne = 29,                     /* op_ne  */
  YYSYMBOL_op_gt = 30,                     /* op_gt  */
  YYSYMBOL_op_lt = 31,                     /* op_lt  */
  YYSYMBOL_err = 32,                       /* err  */
  YYSYMBOL_mc_integer = 33,                /* mc_integer  */
  YYSYMBOL_mc_float = 34,                  /* mc_float  */
  YYSYMBOL_idf = 35,                       /* idf  */
  YYSYMBOL_cst_chaine = 36,                /* cst_chaine  */
  YYSYMBOL_cst_int = 37,                   /* cst_int  */
  YYSYMBOL_cst_float = 38,                 /* cst_float  */
  YYSYMBOL_39_ = 39,                       /* '+'  */
  YYSYMBOL_40_ = 40,                       /* '-'  */
  YYSYMBOL_41_ = 41,                       /* '*'  */
  YYSYMBOL_42_ = 42,                       /* '/'  */
  YYSYMBOL_UMINUS = 43,                    /* UMINUS  */
  YYSYMBOL_44_ = 44,                       /* ';'  */
  YYSYMBOL_45_ = 45,                       /* ':'  */
  YYSYMBOL_46_ = 46,                       /* '{'  */
  YYSYMBOL_47_ = 47,                       /* '}'  */
  YYSYMBOL_48_ = 48,                       /* '['  */
  YYSYMBOL_49_ = 49,                       /* ']'  */
  YYSYMBOL_50_ = 50,                       /* '='  */
  YYSYMBOL_51_ = 51,                       /* '|'  */
  YYSYMBOL_52_ = 52,                       /* '('  */
  YYSYMBOL_53_ = 53,                       /* ')'  */
  YYSYMBOL_54_ = 54,                       /* ','  */
  YYSYMBOL_YYACCEPT = 55,                  /* $accept  */
  YYSYMBOL_Programme = 56,                 /* Programme  */
  YYSYMBOL_57_1 = 57,                      /* $@1  */
  YYSYMBOL_PartieDeclaration = 58,         /* PartieDeclaration  */
  YYSYMBOL_Declaration = 59,               /* Declaration  */
  YYSYMBOL_DeclSimple = 60,                /* DeclSimple  */
  YYSYMBOL_DefineBody = 61,                /* DefineBody  */
  YYSYMBOL_MultiVarList = 62,              /* MultiVarList  */
  YYSYMBOL_Type = 63,                      /* Type  */
  YYSYMBOL_DeclConstante = 64,             /* DeclConstante  */
  YYSYMBOL_PartieInstruction = 65,         /* PartieInstruction  */
  YYSYMBOL_Instruction = 66,               /* Instruction  */
  YYSYMBOL_InstrAffectation = 67,          /* InstrAffectation  */
  YYSYMBOL_CondA = 68,                     /* CondA  */
  YYSYMBOL_CondB = 69,                     /* CondB  */
  YYSYMBOL_InstrCondition = 70,            /* InstrCondition  */
  YYSYMBOL_WhileA = 71,                    /* WhileA  */
  YYSYMBOL_InstrBoucleWhile = 72,          /* InstrBoucleWhile  */
  YYSYMBOL_73_2 = 73,                      /* $@2  */
  YYSYMBOL_InstrBoucleFor = 74,            /* InstrBoucleFor  */
  YYSYMBOL_75_3 = 75,                      /* $@3  */
  YYSYMBOL_InstrLecture = 76,              /* InstrLecture  */
  YYSYMBOL_InstrEcriture = 77,             /* InstrEcriture  */
  YYSYMBOL_ListeEcriture = 78,             /* ListeEcriture  */
  YYSYMBOL_ElemEcriture = 79,              /* ElemEcriture  */
  YYSYMBOL_FacteurSimple = 80,             /* FacteurSimple  */
  YYSYMBOL_Terme = 81,                     /* Terme  */
  YYSYMBOL_ExprArith = 82,                 /* ExprArith  */
  YYSYMBOL_ExprComp = 83,                  /* ExprComp  */
  YYSYMBOL_ExprLogique = 84,               /* ExprLogique  */
  YYSYMBOL_Expression = 85                 /* Expression  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   181

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  55
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  31
/* YYNRULES -- Number of rules.  */
#define YYNRULES  69
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  171

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   294


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      52,    53,    41,    39,    54,    40,     2,    42,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    45,    44,
       2,    50,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    48,     2,    49,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    46,    51,    47,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    43
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   124,   124,   123,   148,   149,   153,   154,   161,   166,
     179,   198,   216,   228,   255,   261,   272,   273,   280,   294,
     314,   315,   319,   320,   321,   322,   323,   324,   325,   344,
     378,   419,   428,   440,   447,   465,   476,   475,   517,   516,
     600,   621,   625,   626,   630,   635,   651,   683,   702,   716,
     722,   725,   733,   743,   750,   764,   768,   775,   782,   786,
     793,   800,   807,   814,   821,   828,   832,   839,   846,   850
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "mc_beginproject",
  "mc_endproject", "mc_setup", "mc_run", "mc_define", "mc_const", "mc_if",
  "mc_then", "mc_else", "mc_endif", "mc_loop", "mc_while", "mc_endloop",
  "mc_for", "mc_in", "mc_to", "mc_endfor", "mc_and", "mc_or", "mc_non",
  "mc_input", "mc_output", "op_affect", "op_ge", "op_le", "op_eq", "op_ne",
  "op_gt", "op_lt", "err", "mc_integer", "mc_float", "idf", "cst_chaine",
  "cst_int", "cst_float", "'+'", "'-'", "'*'", "'/'", "UMINUS", "';'",
  "':'", "'{'", "'}'", "'['", "']'", "'='", "'|'", "'('", "')'", "','",
  "$accept", "Programme", "$@1", "PartieDeclaration", "Declaration",
  "DeclSimple", "DefineBody", "MultiVarList", "Type", "DeclConstante",
  "PartieInstruction", "Instruction", "InstrAffectation", "CondA", "CondB",
  "InstrCondition", "WhileA", "InstrBoucleWhile", "$@2", "InstrBoucleFor",
  "$@3", "InstrLecture", "InstrEcriture", "ListeEcriture", "ElemEcriture",
  "FacteurSimple", "Terme", "ExprArith", "ExprComp", "ExprLogique",
  "Expression", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-68)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      17,    -3,    15,    -5,   -68,   -68,    41,     9,   -68,    72,
      36,    30,    57,   -68,   -68,   -68,    38,   -41,    60,   -15,
      68,   -68,    28,    98,   -68,   -26,    99,   -26,     0,   -68,
     -68,   -26,    88,   -68,   -68,   -68,    89,    93,    91,   126,
     106,    92,    94,   -20,   138,   -68,   -68,   101,   134,   -68,
      53,   -68,   -68,   -68,   -68,   104,    12,    35,   -68,    53,
      97,   133,   116,    63,    53,    53,   108,   -68,   107,    53,
     109,   -68,   -68,    53,    53,   -68,    54,    80,   -68,    21,
     117,   -68,   -68,   111,   112,    49,   -68,    53,   105,   -68,
      74,   -68,    96,   -68,   115,   113,   -68,     5,   -68,   -68,
      53,   -68,   110,    53,    53,    53,    53,    53,    53,    53,
      53,    53,    53,    53,    53,   114,   118,   -68,   -68,   151,
     146,   121,   122,    63,   -68,   143,   157,    10,   123,   -68,
     -68,   -68,    90,    90,    90,    90,    90,    90,    54,    54,
     -68,   -68,   -68,   -68,   125,    53,   -68,   -68,   -68,    53,
     127,   161,   -68,   -68,   -68,   128,   131,   -68,   132,    42,
     -68,   -68,   -68,   162,   -68,   135,    47,   -68,   159,   136,
     -68
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     2,     0,     0,     5,     0,
       0,     0,     0,     4,     6,     7,     0,     0,     0,     0,
       0,    21,     0,     0,     8,     0,     0,     0,     0,    16,
      17,     0,    12,    15,    13,    14,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    20,    22,     0,     0,    23,
       0,    24,    25,    26,    27,     0,     0,     0,    28,     0,
       0,     0,     0,     0,     0,     0,     0,    21,     0,     0,
      47,    48,    49,     0,     0,    55,    58,    65,    68,     0,
       0,    10,    11,     0,     0,     0,    35,     0,     0,    44,
       0,    43,    69,    45,     0,     0,     3,     0,    21,    52,
       0,    51,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    18,    19,     0,
       0,     0,     0,     0,    29,     0,    32,     0,     0,    50,
      53,    54,    61,    62,    63,    64,    59,    60,    56,    57,
      66,    67,    36,     9,     0,     0,    40,    41,    42,     0,
       0,     0,    46,    21,    31,     0,     0,    34,     0,     0,
      38,    30,    33,     0,    21,     0,     0,    37,     0,     0,
      39
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -68,   -68,   -68,   -68,   -68,   -68,   -68,   -68,    87,   -68,
     -67,   -68,   -68,   -68,   -68,   -68,   -68,   -68,   -68,   -68,
     -68,   -68,   -68,   -68,    58,   -36,    20,    16,    22,    -6,
     -62
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     6,     9,    13,    14,    18,    19,    32,    15,
      28,    45,    46,    47,    48,    49,    50,    51,   153,    52,
     164,    53,    54,    90,    91,    75,    76,    77,    78,    92,
      93
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      97,    37,    94,    95,    22,    64,    37,    29,    30,    38,
      23,    37,   102,    39,    38,     4,    40,    41,    39,    38,
       1,    40,    41,    39,    42,   120,    40,    41,    65,    42,
      25,   127,     3,    99,    42,    43,    26,   101,   128,     5,
      43,   113,   114,    37,    79,    43,     7,    44,    37,    81,
      82,    38,   126,    85,     8,    39,    38,   151,    40,    41,
      39,    29,    30,    40,    41,    17,    42,   130,   131,   113,
     114,    42,    83,    84,   115,    69,    31,    43,    10,    11,
      12,    16,    43,   155,    21,    69,   159,   156,    70,   163,
      71,    72,    20,    73,   168,   103,   104,   166,    70,    89,
      71,    72,   119,    73,    24,    74,   105,   106,   107,   108,
     109,   110,    34,    27,    36,    74,   113,   114,    55,   111,
     112,   132,   133,   134,   135,   136,   137,   122,   123,   111,
     112,   138,   139,    33,    35,   140,   141,    58,    56,    57,
      60,    61,    66,    59,    62,    68,    63,    67,    80,    86,
      87,    88,    96,    98,   116,   117,   118,   100,   121,   124,
     142,   144,   125,   129,   145,   146,   147,   143,   149,   150,
     154,   157,   152,   158,   160,   161,   162,   165,   169,   167,
     170,   148
};

static const yytype_uint8 yycheck[] =
{
      67,     1,    64,    65,    45,    25,     1,    33,    34,     9,
      51,     1,    74,    13,     9,     0,    16,    17,    13,     9,
       3,    16,    17,    13,    24,    87,    16,    17,    48,    24,
      45,    98,    35,    69,    24,    35,    51,    73,   100,    44,
      35,    20,    21,     1,    50,    35,     5,    47,     1,    37,
      38,     9,    47,    59,    45,    13,     9,    47,    16,    17,
      13,    33,    34,    16,    17,    35,    24,   103,   104,    20,
      21,    24,    37,    38,    53,    22,    48,    35,     6,     7,
       8,    45,    35,   145,    46,    22,   153,   149,    35,    47,
      37,    38,    35,    40,    47,    41,    42,   164,    35,    36,
      37,    38,    53,    40,    44,    52,    26,    27,    28,    29,
      30,    31,    25,    45,    27,    52,    20,    21,    31,    39,
      40,   105,   106,   107,   108,   109,   110,    53,    54,    39,
      40,   111,   112,    35,    35,   113,   114,    44,    50,    50,
      14,    35,     4,    52,    52,    11,    52,    46,    44,    52,
      17,    35,    44,    46,    37,    44,    44,    48,    53,    44,
      46,    10,    49,    53,    18,    44,    44,    49,    25,    12,
      45,    44,    49,    12,    46,    44,    44,    15,    19,    44,
      44,   123
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    56,    35,     0,    44,    57,     5,    45,    58,
       6,     7,     8,    59,    60,    64,    45,    35,    61,    62,
      35,    46,    45,    51,    44,    45,    51,    45,    65,    33,
      34,    48,    63,    35,    63,    35,    63,     1,     9,    13,
      16,    17,    24,    35,    47,    66,    67,    68,    69,    70,
      71,    72,    74,    76,    77,    63,    50,    50,    44,    52,
      14,    35,    52,    52,    25,    48,     4,    46,    11,    22,
      35,    37,    38,    40,    52,    80,    81,    82,    83,    84,
      44,    37,    38,    37,    38,    84,    52,    17,    35,    36,
      78,    79,    84,    85,    85,    85,    44,    65,    46,    80,
      48,    80,    85,    41,    42,    26,    27,    28,    29,    30,
      31,    39,    40,    20,    21,    53,    37,    44,    44,    53,
      85,    53,    53,    54,    44,    49,    47,    65,    85,    53,
      80,    80,    82,    82,    82,    82,    82,    82,    81,    81,
      83,    83,    46,    49,    10,    18,    44,    44,    79,    25,
      12,    47,    49,    73,    45,    85,    85,    44,    12,    65,
      46,    44,    44,    47,    75,    15,    65,    44,    47,    19,
      44
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    55,    57,    56,    58,    58,    59,    59,    60,    61,
      61,    61,    61,    61,    62,    62,    63,    63,    64,    64,
      65,    65,    66,    66,    66,    66,    66,    66,    66,    67,
      67,    68,    69,    70,    70,    71,    73,    72,    75,    74,
      76,    77,    78,    78,    79,    79,    80,    80,    80,    80,
      80,    80,    80,    81,    81,    81,    82,    82,    82,    83,
      83,    83,    83,    83,    83,    83,    84,    84,    84,    85
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,    14,     2,     0,     1,     1,     3,     7,
       5,     5,     3,     3,     3,     3,     1,     1,     7,     7,
       2,     0,     1,     1,     1,     1,     1,     1,     2,     4,
       7,     6,     4,     7,     6,     3,     0,     9,     0,    12,
       5,     5,     3,     1,     1,     1,     4,     1,     1,     1,
       3,     2,     2,     3,     3,     1,     3,     3,     1,     3,
       3,     3,     3,     3,     3,     1,     3,     3,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 124 "syn.y"
        {
            if (rechercheType((yyvsp[-1].str)) != 0) {
                ERR_SEM((yyvsp[-1].str), "Nom de programme deja utilise");
            } else {
                insererAvecType((yyvsp[-1].str), NAT_PROG, "prog", nb_ligne, nb_col);
                printf("[Compilation] Debut du programme : %s\n", (yyvsp[-1].str));
            }
            free((yyvsp[-1].str));
        }
#line 1324 "build/syn.tab.c"
    break;

  case 3: /* Programme: mc_beginproject idf ';' $@1 mc_setup ':' PartieDeclaration mc_run ':' '{' PartieInstruction '}' mc_endproject ';'  */
#line 136 "syn.y"
        {
            quadr("HALT", "vide", "vide", "vide");
            printf("[Compilation] Fin du programme : %d erreur(s) semantique(s), "
                   "%d avertissement(s).\n",
                   nbErreursSemantiques, nbAvertissements);
        }
#line 1335 "build/syn.tab.c"
    break;

  case 9: /* DefineBody: idf ':' '[' Type ';' cst_int ']'  */
#line 167 "syn.y"
        {
            if (rechercheType((yyvsp[-6].str)) != 0) {
                ERR_SEM((yyvsp[-6].str), "Double declaration du tableau");
            } else if ((yyvsp[-1].entier) <= 0) {
                ERR_SEM((yyvsp[-6].str), "Taille du tableau doit etre > 0 (valeur donnee : %d)", (yyvsp[-1].entier));
            } else {
                insererTableau((yyvsp[-6].str), SauvType, (yyvsp[-1].entier), nb_ligne, nb_col);
            }
            free((yyvsp[-6].str));
        }
#line 1350 "build/syn.tab.c"
    break;

  case 10: /* DefineBody: idf ':' Type '=' cst_int  */
#line 180 "syn.y"
        {
            if (rechercheType((yyvsp[-4].str)) != 0) {
                ERR_SEM((yyvsp[-4].str), "Double declaration");
            } else {
                /* Vérifier compatibilité type-valeur */
                if (strcmp(SauvType, "float") == 0) {
                    AVERT((yyvsp[-4].str), "Affectation d'un entier a un flottant (conversion implicite)");
                }
                sprintf(tmpStr, "%d", (yyvsp[0].entier));
                insererAvecType((yyvsp[-4].str), NAT_IDF, SauvType, nb_ligne, nb_col);
                insererType((yyvsp[-4].str), SauvType);
                mettreAJourValeur((yyvsp[-4].str), tmpStr);
                quadr("=", tmpStr, "vide", (yyvsp[-4].str));
            }
            free((yyvsp[-4].str));
        }
#line 1371 "build/syn.tab.c"
    break;

  case 11: /* DefineBody: idf ':' Type '=' cst_float  */
#line 199 "syn.y"
        {
            if (rechercheType((yyvsp[-4].str)) != 0) {
                ERR_SEM((yyvsp[-4].str), "Double declaration");
            } else {
                if (strcmp(SauvType, "integer") == 0) {
                    AVERT((yyvsp[-4].str), "Affectation d'un reel a un entier (troncature)");
                }
                sprintf(tmpStr, "%f", (yyvsp[0].reel));
                insererAvecType((yyvsp[-4].str), NAT_IDF, SauvType, nb_ligne, nb_col);
                insererType((yyvsp[-4].str), SauvType);
                mettreAJourValeur((yyvsp[-4].str), tmpStr);
                quadr("=", tmpStr, "vide", (yyvsp[-4].str));
            }
            free((yyvsp[-4].str));
        }
#line 1391 "build/syn.tab.c"
    break;

  case 12: /* DefineBody: idf ':' Type  */
#line 217 "syn.y"
        {
            if (rechercheType((yyvsp[-2].str)) != 0) {
                ERR_SEM((yyvsp[-2].str), "Double declaration");
            } else {
                insererAvecType((yyvsp[-2].str), NAT_IDF, SauvType, nb_ligne, nb_col);
                insererType((yyvsp[-2].str), SauvType);
            }
            free((yyvsp[-2].str));
        }
#line 1405 "build/syn.tab.c"
    break;

  case 13: /* DefineBody: MultiVarList ':' Type  */
#line 229 "syn.y"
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
#line 1433 "build/syn.tab.c"
    break;

  case 14: /* MultiVarList: MultiVarList '|' idf  */
#line 256 "syn.y"
        {
            strncat(pendingVars, "|",  sizeof(pendingVars)-strlen(pendingVars)-1);
            strncat(pendingVars, (yyvsp[0].str),   sizeof(pendingVars)-strlen(pendingVars)-1);
            free((yyvsp[0].str));
        }
#line 1443 "build/syn.tab.c"
    break;

  case 15: /* MultiVarList: idf '|' idf  */
#line 262 "syn.y"
        {
            strncpy(pendingVars, (yyvsp[-2].str), sizeof(pendingVars)-1);
            pendingVars[sizeof(pendingVars)-1] = '\0';
            strncat(pendingVars, "|",  sizeof(pendingVars)-strlen(pendingVars)-1);
            strncat(pendingVars, (yyvsp[0].str),   sizeof(pendingVars)-strlen(pendingVars)-1);
            free((yyvsp[-2].str)); free((yyvsp[0].str));
        }
#line 1455 "build/syn.tab.c"
    break;

  case 16: /* Type: mc_integer  */
#line 272 "syn.y"
                 { strncpy(SauvType, (yyvsp[0].str), sizeof(SauvType)-1); free((yyvsp[0].str)); }
#line 1461 "build/syn.tab.c"
    break;

  case 17: /* Type: mc_float  */
#line 273 "syn.y"
                 { strncpy(SauvType, (yyvsp[0].str), sizeof(SauvType)-1); free((yyvsp[0].str)); }
#line 1467 "build/syn.tab.c"
    break;

  case 18: /* DeclConstante: mc_const idf ':' Type '=' cst_int ';'  */
#line 281 "syn.y"
        {
            if (rechercheType((yyvsp[-5].str)) != 0) {
                ERR_SEM((yyvsp[-5].str), "Double declaration de la constante");
            } else {
                if (strcmp(SauvType, "float") == 0) {
                    AVERT((yyvsp[-5].str), "Affectation d'un entier a une constante flottante");
                }
                sprintf(tmpStr, "%d", (yyvsp[-1].entier));
                insererConstante((yyvsp[-5].str), SauvType, tmpStr, nb_ligne, nb_col);
                quadr("=", tmpStr, "vide", (yyvsp[-5].str));
            }
            free((yyvsp[-5].str));
        }
#line 1485 "build/syn.tab.c"
    break;

  case 19: /* DeclConstante: mc_const idf ':' Type '=' cst_float ';'  */
#line 295 "syn.y"
        {
            if (rechercheType((yyvsp[-5].str)) != 0) {
                ERR_SEM((yyvsp[-5].str), "Double declaration de la constante");
            } else {
                if (strcmp(SauvType, "integer") == 0) {
                    AVERT((yyvsp[-5].str), "Affectation d'un reel a une constante entiere (troncature)");
                }
                sprintf(tmpStr, "%f", (yyvsp[-1].reel));
                insererConstante((yyvsp[-5].str), SauvType, tmpStr, nb_ligne, nb_col);
                quadr("=", tmpStr, "vide", (yyvsp[-5].str));
            }
            free((yyvsp[-5].str));
        }
#line 1503 "build/syn.tab.c"
    break;

  case 28: /* Instruction: error ';'  */
#line 326 "syn.y"
        {
            fprintf(stderr,
                "ERREUR SYNTAXIQUE, ligne %d, colonne %d : "
                "instruction mal formee\n", nb_ligne, nb_col);
            yyerrok;
        }
#line 1514 "build/syn.tab.c"
    break;

  case 29: /* InstrAffectation: idf op_affect Expression ';'  */
#line 345 "syn.y"
        {
            if (rechercheType((yyvsp[-3].str)) == 0) {
                ERR_SEM((yyvsp[-3].str), "Variable non declaree");
            } else {
                Entree *e = rechercherEntree((yyvsp[-3].str));
                if (e && strcmp(e->codeEntite, NAT_CST) == 0) {
                    ERR_SEM((yyvsp[-3].str), "Modification d'une constante interdite");
                } else if (e && strcmp(e->codeEntite, NAT_TAB) == 0) {
                    ERR_SEM((yyvsp[-3].str), "Affectation a un tableau sans indice");
                } else {
                    /* Vérification de compatibilité de types */
                    if (e && (yyvsp[-1].str)) {
                        Entree *eExpr = rechercherEntree((yyvsp[-1].str));
                        if (eExpr && strlen(eExpr->typeEntite) > 0 &&
                            strlen(e->typeEntite) > 0 &&
                            strcmp(e->typeEntite, eExpr->typeEntite) != 0)
                        {
                            AVERT((yyvsp[-3].str),
                                "Incompatibilite de type : '%s' est %s, "
                                "expression est %s",
                                (yyvsp[-3].str), e->typeEntite, eExpr->typeEntite);
                        }
                        /* Marquer la variable comme initialisée */
                        mettreAJourValeur((yyvsp[-3].str), (yyvsp[-1].str));
                    }
                    quadr("=", (yyvsp[-1].str) ? (yyvsp[-1].str) : "0", "vide", (yyvsp[-3].str));
                }
            }
            free((yyvsp[-3].str));
            if ((yyvsp[-1].str)) free((yyvsp[-1].str));
        }
#line 1550 "build/syn.tab.c"
    break;

  case 30: /* InstrAffectation: idf '[' Expression ']' op_affect Expression ';'  */
#line 379 "syn.y"
        {
            if (rechercheType((yyvsp[-6].str)) == 0) {
                ERR_SEM((yyvsp[-6].str), "Tableau non declare");
            } else {
                Entree *e = rechercherEntree((yyvsp[-6].str));
                if (e && strcmp(e->codeEntite, NAT_TAB) != 0) {
                    ERR_SEM((yyvsp[-6].str), "'%s' n'est pas un tableau", (yyvsp[-6].str));
                } else {
                    /* Vérification d'index si connu à la compilation */
                    if (e && (yyvsp[-4].str)) {
                        char *endp;
                        long idx = strtol((yyvsp[-4].str), &endp, 10);
                        if (*endp == '\0') {   /* index constant */
                            if (idx < 0) {
                                ERR_SEM((yyvsp[-6].str), "Index negatif (%ld) pour le tableau '%s'", idx, (yyvsp[-6].str));
                            } else if (idx >= (long)e->taille) {
                                ERR_SEM((yyvsp[-6].str),
                                    "Index %ld hors bornes pour '%s' (taille = %d)",
                                    idx, (yyvsp[-6].str), e->taille);
                            }
                        }
                    }
                    quadr("TAB=", (yyvsp[-1].str) ? (yyvsp[-1].str) : "0", (yyvsp[-4].str) ? (yyvsp[-4].str) : "0", (yyvsp[-6].str));
                }
            }
            free((yyvsp[-6].str));
            if ((yyvsp[-4].str)) free((yyvsp[-4].str));
            if ((yyvsp[-1].str)) free((yyvsp[-1].str));
        }
#line 1584 "build/syn.tab.c"
    break;

  case 31: /* CondA: mc_if '(' ExprLogique ')' mc_then ':'  */
#line 420 "syn.y"
        {
            (yyval.entier) = qc;
            quadr("BZ", "", (yyvsp[-3].str), "vide");
            if ((yyvsp[-3].str)) free((yyvsp[-3].str));
        }
#line 1594 "build/syn.tab.c"
    break;

  case 32: /* CondB: CondA '{' PartieInstruction '}'  */
#line 429 "syn.y"
        {
            (yyval.entier) = qc;
            quadr("BR", "", "vide", "vide");
            /* Patcher le BZ : destination = quad courant (début else) */
            sprintf(tmpStr, "%d", qc);
            updateQuad((yyvsp[-3].entier), 1, tmpStr);
        }
#line 1606 "build/syn.tab.c"
    break;

  case 33: /* InstrCondition: CondB mc_else '{' PartieInstruction '}' mc_endif ';'  */
#line 441 "syn.y"
        {
            /* Patcher le BR : destination = quad courant (après endif) */
            sprintf(tmpStr, "%d", qc);
            updateQuad((yyvsp[-6].entier), 1, tmpStr);
        }
#line 1616 "build/syn.tab.c"
    break;

  case 34: /* InstrCondition: CondA '{' PartieInstruction '}' mc_endif ';'  */
#line 448 "syn.y"
        {
            sprintf(tmpStr, "%d", qc);
            updateQuad((yyvsp[-5].entier), 1, tmpStr);
        }
#line 1625 "build/syn.tab.c"
    break;

  case 35: /* WhileA: mc_loop mc_while '('  */
#line 466 "syn.y"
        {
            if (whileProfondeur < MAX_WHILE_DEPTH) {
                whileDebutPile[whileProfondeur] = qc;
            }
            (yyval.entier) = qc;
        }
#line 1636 "build/syn.tab.c"
    break;

  case 36: /* $@2: %empty  */
#line 476 "syn.y"
        {
            quadr("BZ", "", (yyvsp[-2].str), "vide");
            if ((yyvsp[-2].str)) free((yyvsp[-2].str));
            if (whileProfondeur < MAX_WHILE_DEPTH) {
                whileBZPile[whileProfondeur] = qc - 1;
                whileProfondeur++;
            }
        }
#line 1649 "build/syn.tab.c"
    break;

  case 37: /* InstrBoucleWhile: WhileA ExprLogique ')' '{' $@2 PartieInstruction '}' mc_endloop ';'  */
#line 485 "syn.y"
        {
            int debut, posBZ;
            if (whileProfondeur > 0) {
                whileProfondeur--;
                debut = whileDebutPile[whileProfondeur];
                posBZ = whileBZPile[whileProfondeur];
            } else {
                debut = (yyvsp[-8].entier);
                posBZ = qc - 1;
            }
            sprintf(tmpStr, "%d", debut);
            quadr("BR", tmpStr, "vide", "vide");
            sprintf(tmpStr, "%d", qc);
            updateQuad(posBZ, 1, tmpStr);
        }
#line 1669 "build/syn.tab.c"
    break;

  case 38: /* $@3: %empty  */
#line 517 "syn.y"
        {
            /* ── Vérifications sémantiques ── */
            if (rechercheType((yyvsp[-5].str)) == 0) {
                /* Variable de boucle non déclarée : on la crée automatiquement */
                AVERT((yyvsp[-5].str), "Variable de boucle '%s' non declaree, creation implicite", (yyvsp[-5].str));
                insererAvecType((yyvsp[-5].str), NAT_IDF, "integer", nb_ligne, nb_col);
            } else {
                Entree *e = rechercherEntree((yyvsp[-5].str));
                if (e && strcmp(e->codeEntite, NAT_CST) == 0) {
                    ERR_SEM((yyvsp[-5].str), "Variable de boucle '%s' est une constante (interdit)", (yyvsp[-5].str));
                } else if (e && strcmp(e->typeEntite, "float") == 0) {
                    AVERT((yyvsp[-5].str), "Variable de boucle '%s' est de type float (utiliser integer)", (yyvsp[-5].str));
                }
            }

            /* Vérifier bornes si constantes connues */
            if ((yyvsp[-3].str) && (yyvsp[-1].str)) {
                char *ep1, *ep2;
                long debut = strtol((yyvsp[-3].str), &ep1, 10);
                long fin   = strtol((yyvsp[-1].str), &ep2, 10);
                if (*ep1 == '\0' && *ep2 == '\0' && debut > fin) {
                    AVERT((yyvsp[-5].str), "Boucle for : borne debut (%ld) > borne fin (%ld), "
                              "corps jamais execute", debut, fin);
                }
            }

            /* 1. Initialiser : var = debut */
            quadr("=", (yyvsp[-3].str) ? (yyvsp[-3].str) : "0", "vide", (yyvsp[-5].str));

            /* 2-4. Condition et BZ de sortie (empilés pour for imbriqués) */
            if (forProfondeur < MAX_FOR_DEPTH) {
                forTestPile[forProfondeur] = qc;
            }
            {
                char *tcond = strdup(nouvTemp());
                quadr("<=", (yyvsp[-5].str), (yyvsp[-1].str) ? (yyvsp[-1].str) : "0", tcond);
                if (forProfondeur < MAX_FOR_DEPTH) {
                    forBZPile[forProfondeur] = qc;
                    forProfondeur++;
                }
                quadr("BZ", "", tcond, "vide");
                free(tcond);
            }

            if ((yyvsp[-3].str)) free((yyvsp[-3].str));
            if ((yyvsp[-1].str)) free((yyvsp[-1].str));
        }
#line 1721 "build/syn.tab.c"
    break;

  case 39: /* InstrBoucleFor: mc_for idf mc_in Expression mc_to Expression '{' $@3 PartieInstruction '}' mc_endfor ';'  */
#line 565 "syn.y"
        {
            int testStart, posBZ;
            char *tinc;

            /* 5. Incrément : var = var + 1 */
            tinc = strdup(nouvTemp());
            quadr("+", (yyvsp[-10].str), "1", tinc);
            quadr("=", tinc, "vide", (yyvsp[-10].str));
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

            free((yyvsp[-10].str));
        }
#line 1755 "build/syn.tab.c"
    break;

  case 40: /* InstrLecture: mc_in '(' idf ')' ';'  */
#line 601 "syn.y"
        {
            if (rechercheType((yyvsp[-2].str)) == 0) {
                ERR_SEM((yyvsp[-2].str), "Variable non declaree");
            } else {
                Entree *e = rechercherEntree((yyvsp[-2].str));
                if (e && strcmp(e->codeEntite, NAT_CST) == 0) {
                    ERR_SEM((yyvsp[-2].str), "Lecture dans une constante '%s' est interdite", (yyvsp[-2].str));
                } else if (e && strcmp(e->codeEntite, NAT_TAB) == 0) {
                    ERR_SEM((yyvsp[-2].str), "Lecture dans un tableau sans indice '%s'", (yyvsp[-2].str));
                } else {
                    quadr("IN", "vide", "vide", (yyvsp[-2].str));
                    /* Marquer comme initialisée */
                    if (e) mettreAJourValeur((yyvsp[-2].str), "?");
                }
            }
            free((yyvsp[-2].str));
        }
#line 1777 "build/syn.tab.c"
    break;

  case 44: /* ElemEcriture: cst_chaine  */
#line 631 "syn.y"
        {
            quadr("OUT", (yyvsp[0].str), "vide", "vide");
            free((yyvsp[0].str));
        }
#line 1786 "build/syn.tab.c"
    break;

  case 45: /* ElemEcriture: Expression  */
#line 636 "syn.y"
        {
            quadr("OUT", (yyvsp[0].str) ? (yyvsp[0].str) : "0", "vide", "vide");
            if ((yyvsp[0].str)) free((yyvsp[0].str));
        }
#line 1795 "build/syn.tab.c"
    break;

  case 46: /* FacteurSimple: idf '[' Expression ']'  */
#line 652 "syn.y"
        {
            Entree *e = rechercherEntree((yyvsp[-3].str));
            if (!e || rechercheType((yyvsp[-3].str)) == 0) {
                ERR_SEM((yyvsp[-3].str), "Tableau non declare");
                (yyval.str) = strdup("0");
            } else if (strcmp(e->codeEntite, NAT_TAB) != 0) {
                ERR_SEM((yyvsp[-3].str), "'%s' n'est pas un tableau", (yyvsp[-3].str));
                (yyval.str) = strdup("0");
            } else {
                /* Vérification d'index si connu */
                if ((yyvsp[-1].str)) {
                    char *endp;
                    long idx = strtol((yyvsp[-1].str), &endp, 10);
                    if (*endp == '\0') {
                        if (idx < 0) {
                            ERR_SEM((yyvsp[-3].str), "Index negatif (%ld) pour '%s'", idx, (yyvsp[-3].str));
                        } else if (idx >= (long)e->taille) {
                            ERR_SEM((yyvsp[-3].str),
                                "Index %ld hors bornes pour '%s' (taille = %d)",
                                idx, (yyvsp[-3].str), e->taille);
                        }
                    }
                }
                char *tmp = strdup(nouvTemp());
                quadr("=TAB", (yyvsp[-3].str), (yyvsp[-1].str) ? (yyvsp[-1].str) : "0", tmp);
                (yyval.str) = tmp;
            }
            free((yyvsp[-3].str));
            if ((yyvsp[-1].str)) free((yyvsp[-1].str));
        }
#line 1830 "build/syn.tab.c"
    break;

  case 47: /* FacteurSimple: idf  */
#line 684 "syn.y"
        {
            if (rechercheType((yyvsp[0].str)) == 0) {
                ERR_SEM((yyvsp[0].str), "Variable non declaree");
                (yyval.str) = strdup("0");
                free((yyvsp[0].str));
            } else {
                Entree *e = rechercherEntree((yyvsp[0].str));
                /* Avertissement variable non initialisée */
                if (e &&
                    strcmp(e->codeEntite, NAT_IDF) == 0 &&
                    strlen(e->valeur) == 0)
                {
                    AVERT((yyvsp[0].str), "Variable '%s' utilisee avant initialisation", (yyvsp[0].str));
                }
                (yyval.str) = (yyvsp[0].str);
            }
        }
#line 1852 "build/syn.tab.c"
    break;

  case 48: /* FacteurSimple: cst_int  */
#line 703 "syn.y"
        {
            /* Vérifier bornes 16 bits */
            if ((yyvsp[0].entier) < -32768 || (yyvsp[0].entier) > 32767) {
                fprintf(stderr,
                    "ERREUR LEXICALE, ligne %d, colonne %d, '%d' : "
                    "constante entiere hors bornes [-32768..32767]\n",
                    nb_ligne, nb_col, (yyvsp[0].entier));
                nbErreursSemantiques++;
            }
            sprintf(tmpStr, "%d", (yyvsp[0].entier));
            (yyval.str) = strdup(tmpStr);
        }
#line 1869 "build/syn.tab.c"
    break;

  case 49: /* FacteurSimple: cst_float  */
#line 717 "syn.y"
        {
            sprintf(tmpStr, "%f", (yyvsp[0].reel));
            (yyval.str) = strdup(tmpStr);
        }
#line 1878 "build/syn.tab.c"
    break;

  case 50: /* FacteurSimple: '(' Expression ')'  */
#line 723 "syn.y"
        { (yyval.str) = (yyvsp[-1].str); }
#line 1884 "build/syn.tab.c"
    break;

  case 51: /* FacteurSimple: '-' FacteurSimple  */
#line 726 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("UMINUS", (yyvsp[0].str), "vide", tmp);
            (yyval.str) = tmp;
            if ((yyvsp[0].str)) free((yyvsp[0].str));
        }
#line 1895 "build/syn.tab.c"
    break;

  case 52: /* FacteurSimple: mc_non FacteurSimple  */
#line 734 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("NOT", (yyvsp[0].str), "vide", tmp);
            (yyval.str) = tmp;
            if ((yyvsp[0].str)) free((yyvsp[0].str));
        }
#line 1906 "build/syn.tab.c"
    break;

  case 53: /* Terme: Terme '*' FacteurSimple  */
#line 744 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("*", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 1917 "build/syn.tab.c"
    break;

  case 54: /* Terme: Terme '/' FacteurSimple  */
#line 751 "syn.y"
        {
            /* Vérification division par zéro à la compilation */
            if ((yyvsp[0].str) && (strcmp((yyvsp[0].str), "0") == 0 || strcmp((yyvsp[0].str), "0.000000") == 0)) {
                ERR_SEM("/", "Division par zero detectee a la compilation");
                (yyval.str) = strdup("0");
                if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            } else {
                char *tmp = strdup(nouvTemp());
                quadr("/", (yyvsp[-2].str), (yyvsp[0].str), tmp);
                if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
                (yyval.str) = tmp;
            }
        }
#line 1935 "build/syn.tab.c"
    break;

  case 55: /* Terme: FacteurSimple  */
#line 764 "syn.y"
                     { (yyval.str) = (yyvsp[0].str); }
#line 1941 "build/syn.tab.c"
    break;

  case 56: /* ExprArith: ExprArith '+' Terme  */
#line 769 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("+", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 1952 "build/syn.tab.c"
    break;

  case 57: /* ExprArith: ExprArith '-' Terme  */
#line 776 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("-", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 1963 "build/syn.tab.c"
    break;

  case 58: /* ExprArith: Terme  */
#line 782 "syn.y"
             { (yyval.str) = (yyvsp[0].str); }
#line 1969 "build/syn.tab.c"
    break;

  case 59: /* ExprComp: ExprArith op_gt ExprArith  */
#line 787 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr(">", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 1980 "build/syn.tab.c"
    break;

  case 60: /* ExprComp: ExprArith op_lt ExprArith  */
#line 794 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("<", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 1991 "build/syn.tab.c"
    break;

  case 61: /* ExprComp: ExprArith op_ge ExprArith  */
#line 801 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr(">=", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 2002 "build/syn.tab.c"
    break;

  case 62: /* ExprComp: ExprArith op_le ExprArith  */
#line 808 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("<=", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 2013 "build/syn.tab.c"
    break;

  case 63: /* ExprComp: ExprArith op_eq ExprArith  */
#line 815 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("==", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 2024 "build/syn.tab.c"
    break;

  case 64: /* ExprComp: ExprArith op_ne ExprArith  */
#line 822 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("!=", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 2035 "build/syn.tab.c"
    break;

  case 65: /* ExprComp: ExprArith  */
#line 828 "syn.y"
                 { (yyval.str) = (yyvsp[0].str); }
#line 2041 "build/syn.tab.c"
    break;

  case 66: /* ExprLogique: ExprLogique mc_and ExprComp  */
#line 833 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("AND", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 2052 "build/syn.tab.c"
    break;

  case 67: /* ExprLogique: ExprLogique mc_or ExprComp  */
#line 840 "syn.y"
        {
            char *tmp = strdup(nouvTemp());
            quadr("OR", (yyvsp[-2].str), (yyvsp[0].str), tmp);
            if ((yyvsp[-2].str)) free((yyvsp[-2].str)); if ((yyvsp[0].str)) free((yyvsp[0].str));
            (yyval.str) = tmp;
        }
#line 2063 "build/syn.tab.c"
    break;

  case 68: /* ExprLogique: ExprComp  */
#line 846 "syn.y"
                { (yyval.str) = (yyvsp[0].str); }
#line 2069 "build/syn.tab.c"
    break;

  case 69: /* Expression: ExprLogique  */
#line 850 "syn.y"
                   { (yyval.str) = (yyvsp[0].str); }
#line 2075 "build/syn.tab.c"
    break;


#line 2079 "build/syn.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 853 "syn.y"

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
