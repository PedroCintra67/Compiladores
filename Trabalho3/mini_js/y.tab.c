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
#line 1 "mini_js.y"

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

// --- ESTRUTURAS E TABELA DE SÍMBOLOS ---
struct Symbol {
  string kind;
  int line;
};
map<string, Symbol> symbolTable;

int linha = 1, coluna = 1;

struct Atributos {
  vector<string> c;
  int linha = 0, coluna = 0;
  void clear() { c.clear(); }
};
#define YYSTYPE Atributos

// --- DECLARAÇÕES DE FUNÇÕES ---
extern "C" int yylex();
int yyparse();
void yyerror(const char *);
extern char* yytext;

vector<string> operator+(vector<string> a, string b);
string gera_label(string prefixo);
vector<string> resolve_enderecos(vector<string> entrada);
void print(vector<string> codigo);

// --- FUNÇÕES SEMÂNTICAS ---
void check_declared(string name, int line) {
  if (symbolTable.find(name) == symbolTable.end()) {
    fprintf(stderr, "Erro na linha %d: a variável '%s' não foi declarada.\n", line, name.c_str());
    exit(1);
  }
}

void declare_var(string name, string kind, int line) {
  if (symbolTable.count(name)) {
    fprintf(stderr, "Erro na linha %d: a variável '%s' já foi declarada na linha %d.\n", line, name.c_str(), symbolTable[name].line);
    exit(1);
  }
  symbolTable[name] = Symbol{kind, line};
}

#line 123 "y.tab.c"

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


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ID = 258,                      /* ID  */
    IF = 259,                      /* IF  */
    ELSE = 260,                    /* ELSE  */
    LET = 261,                     /* LET  */
    PRINT = 262,                   /* PRINT  */
    FOR = 263,                     /* FOR  */
    WHILE = 264,                   /* WHILE  */
    CONST = 265,                   /* CONST  */
    VAR = 266,                     /* VAR  */
    CDOUBLE = 267,                 /* CDOUBLE  */
    CSTRING = 268,                 /* CSTRING  */
    CINT = 269,                    /* CINT  */
    AND = 270,                     /* AND  */
    OR = 271,                      /* OR  */
    ME_IG = 272,                   /* ME_IG  */
    MA_IG = 273,                   /* MA_IG  */
    DIF = 274,                     /* DIF  */
    IGUAL = 275,                   /* IGUAL  */
    MAIS_IGUAL = 276,              /* MAIS_IGUAL  */
    MAIS_MAIS = 277,               /* MAIS_MAIS  */
    IFX = 278                      /* IFX  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define ID 258
#define IF 259
#define ELSE 260
#define LET 261
#define PRINT 262
#define FOR 263
#define WHILE 264
#define CONST 265
#define VAR 266
#define CDOUBLE 267
#define CSTRING 268
#define CINT 269
#define AND 270
#define OR 271
#define ME_IG 272
#define MA_IG 273
#define DIF 274
#define IGUAL 275
#define MAIS_IGUAL 276
#define MAIS_MAIS 277
#define IFX 278

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);



/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_IF = 4,                         /* IF  */
  YYSYMBOL_ELSE = 5,                       /* ELSE  */
  YYSYMBOL_LET = 6,                        /* LET  */
  YYSYMBOL_PRINT = 7,                      /* PRINT  */
  YYSYMBOL_FOR = 8,                        /* FOR  */
  YYSYMBOL_WHILE = 9,                      /* WHILE  */
  YYSYMBOL_CONST = 10,                     /* CONST  */
  YYSYMBOL_VAR = 11,                       /* VAR  */
  YYSYMBOL_CDOUBLE = 12,                   /* CDOUBLE  */
  YYSYMBOL_CSTRING = 13,                   /* CSTRING  */
  YYSYMBOL_CINT = 14,                      /* CINT  */
  YYSYMBOL_AND = 15,                       /* AND  */
  YYSYMBOL_OR = 16,                        /* OR  */
  YYSYMBOL_ME_IG = 17,                     /* ME_IG  */
  YYSYMBOL_MA_IG = 18,                     /* MA_IG  */
  YYSYMBOL_DIF = 19,                       /* DIF  */
  YYSYMBOL_IGUAL = 20,                     /* IGUAL  */
  YYSYMBOL_MAIS_IGUAL = 21,                /* MAIS_IGUAL  */
  YYSYMBOL_MAIS_MAIS = 22,                 /* MAIS_MAIS  */
  YYSYMBOL_IFX = 23,                       /* IFX  */
  YYSYMBOL_24_ = 24,                       /* '='  */
  YYSYMBOL_25_ = 25,                       /* '<'  */
  YYSYMBOL_26_ = 26,                       /* '>'  */
  YYSYMBOL_27_ = 27,                       /* '+'  */
  YYSYMBOL_28_ = 28,                       /* '-'  */
  YYSYMBOL_29_ = 29,                       /* '*'  */
  YYSYMBOL_30_ = 30,                       /* '/'  */
  YYSYMBOL_31_ = 31,                       /* '%'  */
  YYSYMBOL_32_ = 32,                       /* '!'  */
  YYSYMBOL_33_ = 33,                       /* '['  */
  YYSYMBOL_34_ = 34,                       /* '.'  */
  YYSYMBOL_35_ = 35,                       /* ';'  */
  YYSYMBOL_36_ = 36,                       /* '{'  */
  YYSYMBOL_37_ = 37,                       /* '}'  */
  YYSYMBOL_38_ = 38,                       /* ','  */
  YYSYMBOL_39_ = 39,                       /* '('  */
  YYSYMBOL_40_ = 40,                       /* ')'  */
  YYSYMBOL_41_ = 41,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 42,                  /* $accept  */
  YYSYMBOL_S = 43,                         /* S  */
  YYSYMBOL_CMDs = 44,                      /* CMDs  */
  YYSYMBOL_CMD = 45,                       /* CMD  */
  YYSYMBOL_CMD_LET = 46,                   /* CMD_LET  */
  YYSYMBOL_var_list = 47,                  /* var_list  */
  YYSYMBOL_var_decl = 48,                  /* var_decl  */
  YYSYMBOL_CMD_IF = 49,                    /* CMD_IF  */
  YYSYMBOL_CMD_WHILE = 50,                 /* CMD_WHILE  */
  YYSYMBOL_for_init = 51,                  /* for_init  */
  YYSYMBOL_E_optional = 52,                /* E_optional  */
  YYSYMBOL_CMD_FOR = 53,                   /* CMD_FOR  */
  YYSYMBOL_LVALUE = 54,                    /* LVALUE  */
  YYSYMBOL_LVALUEPROP = 55,                /* LVALUEPROP  */
  YYSYMBOL_E = 56                          /* E  */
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
typedef yytype_int8 yy_state_t;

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
#define YYFINAL  38
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   357

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  42
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  15
/* YYNRULES -- Number of rules.  */
#define YYNRULES  55
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  105

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   278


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
       2,     2,     2,    32,     2,     2,     2,    31,     2,     2,
      39,    40,    29,    27,    38,    28,    34,    30,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    35,
      25,    24,    26,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    33,     2,    41,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    36,     2,    37,     2,     2,     2,     2,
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
      15,    16,    17,    18,    19,    20,    21,    22,    23
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    78,    78,    81,    82,    85,    86,    87,    88,    89,
      90,    91,    94,    95,    96,    99,   100,   103,   110,   119,
     125,   133,   143,   144,   147,   148,   151,   169,   172,   173,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201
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
  "\"end of file\"", "error", "\"invalid token\"", "ID", "IF", "ELSE",
  "LET", "PRINT", "FOR", "WHILE", "CONST", "VAR", "CDOUBLE", "CSTRING",
  "CINT", "AND", "OR", "ME_IG", "MA_IG", "DIF", "IGUAL", "MAIS_IGUAL",
  "MAIS_MAIS", "IFX", "'='", "'<'", "'>'", "'+'", "'-'", "'*'", "'/'",
  "'%'", "'!'", "'['", "'.'", "';'", "'{'", "'}'", "','", "'('", "')'",
  "']'", "$accept", "S", "CMDs", "CMD", "CMD_LET", "var_list", "var_decl",
  "CMD_IF", "CMD_WHILE", "for_init", "E_optional", "CMD_FOR", "LVALUE",
  "LVALUEPROP", "E", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-82)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     107,   -82,   -22,    21,   -11,     8,    21,    21,   -82,   -82,
     -82,   -16,   -82,    58,    43,    48,   107,   -82,    15,   -82,
     -82,   -82,    -3,     2,   246,    43,    27,   -82,    14,   123,
      43,   -82,   -82,   -82,   -82,    95,    16,   168,   -82,   -82,
     -82,    43,   -82,    43,    43,    43,    43,    43,    43,    43,
      43,    43,    43,    43,    43,    43,    43,    43,    43,    43,
      51,   -82,   194,    43,    21,    21,    23,   -82,   267,   220,
     -82,   -82,   267,   267,   267,   267,   305,   287,   -21,   -21,
     323,   323,   -21,   -21,    55,    55,   -29,   -29,   -29,   148,
     -82,   107,   267,   -82,   -82,    43,   107,   -82,   -82,    28,
     -82,    43,    25,   107,   -82
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    27,     0,     0,     0,     0,     0,     0,    48,    50,
      49,     0,     7,     0,     0,     0,     2,     4,     0,     8,
       9,    10,    51,    52,     0,     0,    17,    12,    16,    25,
       0,    13,    14,    55,    54,     0,     0,     0,     1,     3,
       5,     0,    34,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     6,     0,     0,     0,     0,     0,    23,    24,     0,
      11,    53,    32,    30,    33,    31,    46,    47,    44,    45,
      43,    42,    40,    41,    35,    36,    37,    38,    39,     0,
      29,     0,    18,    15,    22,    25,     0,    28,    19,     0,
      21,    25,     0,     0,    26
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -82,   -82,    60,   -13,   -82,    -5,   -82,   -82,   -82,   -82,
     -81,   -82,   -82,   -82,   -14
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,    15,    16,    17,    18,    27,    28,    19,    20,    66,
      67,    21,    22,    23,    24
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      37,    31,    32,    39,    59,    60,    54,    55,    56,    57,
      58,    62,    59,    60,    99,    68,    69,    25,    41,    42,
     102,    43,    39,    44,    26,    33,    45,    72,    29,    73,
      74,    75,    76,    77,    78,    79,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    89,     1,    30,    38,    92,
      40,    63,    64,    34,    90,     8,     9,    10,    95,    93,
      94,     1,     2,   101,     3,   103,     4,     5,     6,     7,
       8,     9,    10,    35,     0,     0,    11,     0,    98,    36,
       0,    68,    14,   100,    56,    57,    58,    68,    59,    60,
     104,    11,     0,    12,    13,    34,     0,    14,     1,     2,
       0,     3,     0,     4,     5,     6,     7,     8,     9,    10,
       1,     2,     0,     3,     0,     4,     5,     6,     7,     8,
       9,    10,     0,     0,     0,     0,     1,     0,    11,    65,
      12,    13,    70,     0,    14,     8,     9,    10,     0,     0,
      11,     0,    12,    13,     0,     0,    14,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    11,     0,     0,    36,
       0,     0,    14,    46,    47,    48,    49,    50,    51,     0,
       0,     0,     0,    52,    53,    54,    55,    56,    57,    58,
       0,    59,    60,    46,    47,    48,    49,    50,    51,    97,
       0,     0,     0,    52,    53,    54,    55,    56,    57,    58,
       0,    59,    60,     0,     0,     0,     0,     0,    71,    46,
      47,    48,    49,    50,    51,     0,     0,     0,     0,    52,
      53,    54,    55,    56,    57,    58,     0,    59,    60,     0,
       0,     0,     0,     0,    91,    46,    47,    48,    49,    50,
      51,     0,     0,     0,     0,    52,    53,    54,    55,    56,
      57,    58,     0,    59,    60,     0,     0,     0,     0,     0,
      96,    46,    47,    48,    49,    50,    51,     0,     0,     0,
       0,    52,    53,    54,    55,    56,    57,    58,     0,    59,
      60,    61,    46,    47,    48,    49,    50,    51,     0,     0,
       0,     0,    52,    53,    54,    55,    56,    57,    58,     0,
      59,    60,    46,     0,    48,    49,    50,    51,     0,     0,
       0,     0,    52,    53,    54,    55,    56,    57,    58,     0,
      59,    60,    48,    49,    50,    51,     0,     0,     0,     0,
      52,    53,    54,    55,    56,    57,    58,     0,    59,    60,
      48,    49,     0,     0,     0,     0,     0,     0,    52,    53,
      54,    55,    56,    57,    58,     0,    59,    60
};

static const yytype_int8 yycheck[] =
{
      14,     6,     7,    16,    33,    34,    27,    28,    29,    30,
      31,    25,    33,    34,    95,    29,    30,    39,    21,    22,
     101,    24,    35,    21,     3,    41,    24,    41,    39,    43,
      44,    45,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,     3,    39,     0,    63,
      35,    24,    38,    37,     3,    12,    13,    14,    35,    64,
      65,     3,     4,    35,     6,    40,     8,     9,    10,    11,
      12,    13,    14,    13,    -1,    -1,    33,    -1,    91,    36,
      -1,    95,    39,    96,    29,    30,    31,   101,    33,    34,
     103,    33,    -1,    35,    36,    37,    -1,    39,     3,     4,
      -1,     6,    -1,     8,     9,    10,    11,    12,    13,    14,
       3,     4,    -1,     6,    -1,     8,     9,    10,    11,    12,
      13,    14,    -1,    -1,    -1,    -1,     3,    -1,    33,     6,
      35,    36,    37,    -1,    39,    12,    13,    14,    -1,    -1,
      33,    -1,    35,    36,    -1,    -1,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    33,    -1,    -1,    36,
      -1,    -1,    39,    15,    16,    17,    18,    19,    20,    -1,
      -1,    -1,    -1,    25,    26,    27,    28,    29,    30,    31,
      -1,    33,    34,    15,    16,    17,    18,    19,    20,    41,
      -1,    -1,    -1,    25,    26,    27,    28,    29,    30,    31,
      -1,    33,    34,    -1,    -1,    -1,    -1,    -1,    40,    15,
      16,    17,    18,    19,    20,    -1,    -1,    -1,    -1,    25,
      26,    27,    28,    29,    30,    31,    -1,    33,    34,    -1,
      -1,    -1,    -1,    -1,    40,    15,    16,    17,    18,    19,
      20,    -1,    -1,    -1,    -1,    25,    26,    27,    28,    29,
      30,    31,    -1,    33,    34,    -1,    -1,    -1,    -1,    -1,
      40,    15,    16,    17,    18,    19,    20,    -1,    -1,    -1,
      -1,    25,    26,    27,    28,    29,    30,    31,    -1,    33,
      34,    35,    15,    16,    17,    18,    19,    20,    -1,    -1,
      -1,    -1,    25,    26,    27,    28,    29,    30,    31,    -1,
      33,    34,    15,    -1,    17,    18,    19,    20,    -1,    -1,
      -1,    -1,    25,    26,    27,    28,    29,    30,    31,    -1,
      33,    34,    17,    18,    19,    20,    -1,    -1,    -1,    -1,
      25,    26,    27,    28,    29,    30,    31,    -1,    33,    34,
      17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    25,    26,
      27,    28,    29,    30,    31,    -1,    33,    34
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     6,     8,     9,    10,    11,    12,    13,
      14,    33,    35,    36,    39,    43,    44,    45,    46,    49,
      50,    53,    54,    55,    56,    39,     3,    47,    48,    39,
      39,    47,    47,    41,    37,    44,    36,    56,     0,    45,
      35,    21,    22,    24,    21,    24,    15,    16,    17,    18,
      19,    20,    25,    26,    27,    28,    29,    30,    31,    33,
      34,    35,    56,    24,    38,     6,    51,    52,    56,    56,
      37,    40,    56,    56,    56,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    56,    56,    56,
       3,    40,    56,    47,    47,    35,    40,    41,    45,    52,
      45,    35,    52,    40,    45
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    42,    43,    44,    44,    45,    45,    45,    45,    45,
      45,    45,    46,    46,    46,    47,    47,    48,    48,    49,
      49,    50,    51,    51,    52,    52,    53,    54,    55,    55,
      56,    56,    56,    56,    56,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    56,    56
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     2,     2,     1,     1,     1,
       1,     3,     2,     2,     2,     3,     1,     1,     3,     5,
       7,     5,     2,     1,     1,     0,     9,     1,     4,     3,
       3,     3,     3,     3,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     1,     1,
       1,     1,     1,     3,     2,     2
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
  case 2: /* S: CMDs  */
#line 78 "mini_js.y"
         { print(resolve_enderecos(yyvsp[0].c + ".")); }
#line 1360 "y.tab.c"
    break;

  case 3: /* CMDs: CMDs CMD  */
#line 81 "mini_js.y"
                { yyval.c = yyvsp[-1].c + yyvsp[0].c; }
#line 1366 "y.tab.c"
    break;

  case 6: /* CMD: E ';'  */
#line 86 "mini_js.y"
                  { yyval.c = yyvsp[-1].c + "^"; }
#line 1372 "y.tab.c"
    break;

  case 7: /* CMD: ';'  */
#line 87 "mini_js.y"
                  { yyval.c.clear(); }
#line 1378 "y.tab.c"
    break;

  case 11: /* CMD: '{' CMDs '}'  */
#line 91 "mini_js.y"
                   { yyval.c = yyvsp[-1].c; }
#line 1384 "y.tab.c"
    break;

  case 12: /* CMD_LET: LET var_list  */
#line 94 "mini_js.y"
                       { yyval = yyvsp[0]; }
#line 1390 "y.tab.c"
    break;

  case 13: /* CMD_LET: CONST var_list  */
#line 95 "mini_js.y"
                         { yyval = yyvsp[0]; }
#line 1396 "y.tab.c"
    break;

  case 14: /* CMD_LET: VAR var_list  */
#line 96 "mini_js.y"
                       { yyval = yyvsp[0]; }
#line 1402 "y.tab.c"
    break;

  case 15: /* var_list: var_decl ',' var_list  */
#line 99 "mini_js.y"
                                 { yyval.c = yyvsp[-2].c + yyvsp[0].c; yyval = yyvsp[-2]; yyval += yyvsp[0]; }
#line 1408 "y.tab.c"
    break;

  case 17: /* var_decl: ID  */
#line 104 "mini_js.y"
         {
           string name = yyvsp[0].c[0];
           declare_var(name, "let", yyvsp[0].linha);
           yyval.c = {name, "&"};
           yyval = yyvsp[0]; // Passa os atributos do ID para cima
         }
#line 1419 "y.tab.c"
    break;

  case 18: /* var_decl: ID '=' E  */
#line 111 "mini_js.y"
         {
           string name = yyvsp[-2].c[0];
           declare_var(name, "let", yyvsp[-2].linha);
           yyval.c = {name, "&", name} + yyvsp[0].c + "=" + "^";
           yyval = yyvsp[-2];
         }
#line 1430 "y.tab.c"
    break;

  case 19: /* CMD_IF: IF '(' E ')' CMD  */
#line 120 "mini_js.y"
       {
         string lbl_true = gera_label("if_true");
         string lbl_fim = gera_label("if_fim");
         yyval.c = yyvsp[-2].c + lbl_true + "?" + lbl_fim + "#" + ":" + lbl_true + yyvsp[0].c + ":" + lbl_fim;
       }
#line 1440 "y.tab.c"
    break;

  case 20: /* CMD_IF: IF '(' E ')' CMD ELSE CMD  */
#line 126 "mini_js.y"
       {
         string lbl_true = gera_label("if_true");
         string lbl_fim = gera_label("if_fim");
         yyval.c = yyvsp[-4].c + lbl_true + "?" + yyvsp[0].c + lbl_fim + "#" + ":" + lbl_true + yyvsp[-2].c + ":" + lbl_fim;
       }
#line 1450 "y.tab.c"
    break;

  case 21: /* CMD_WHILE: WHILE '(' E ')' CMD  */
#line 134 "mini_js.y"
          {
            string lbl_cond = gera_label("while_cond");
            string lbl_body = gera_label("while_body");
            string lbl_fim = gera_label("while_fim");
            yyval.c = ":" + lbl_cond + yyvsp[-2].c + lbl_body + "?" + lbl_fim + "#" + ":" + lbl_body + yyvsp[0].c + lbl_cond + "#" + ":" + lbl_fim;
          }
#line 1461 "y.tab.c"
    break;

  case 22: /* for_init: LET var_list  */
#line 143 "mini_js.y"
                        { yyval = yyvsp[0]; }
#line 1467 "y.tab.c"
    break;

  case 24: /* E_optional: E  */
#line 147 "mini_js.y"
               { yyval.c = yyvsp[0].c + "^"; }
#line 1473 "y.tab.c"
    break;

  case 25: /* E_optional: %empty  */
#line 148 "mini_js.y"
             { yyval.c.clear(); }
#line 1479 "y.tab.c"
    break;

  case 26: /* CMD_FOR: FOR '(' for_init ';' E_optional ';' E_optional ')' CMD  */
#line 152 "mini_js.y"
        {
          vector<string> declared_vars;
          if (!yyvsp[-6].c.empty() && yyvsp[-6].c.back() == "&") {
            for(size_t i = 0; i < yyvsp[-6].c.size(); ++i) {
              if (yyvsp[-6].c[i] == "&") declared_vars.push_back(yyvsp[-6].c[i-1]);
            }
          }
          string lbl_cond = gera_label("for_cond");
          string lbl_body = gera_label("for_body");
          string lbl_fim = gera_label("for_fim");
          yyval.c = yyvsp[-6].c + ":" + lbl_cond + yyvsp[-4].c + lbl_body + "?" + lbl_fim + "#" + ":" + lbl_body + yyvsp[0].c + yyvsp[-2].c + lbl_cond + "#" + ":" + lbl_fim;
          for(const auto& var_name : declared_vars) {
            symbolTable.erase(var_name);
          }
        }
#line 1499 "y.tab.c"
    break;

  case 27: /* LVALUE: ID  */
#line 169 "mini_js.y"
            { check_declared(yyvsp[0].c[0], yyvsp[0].linha); yyval = yyvsp[0]; }
#line 1505 "y.tab.c"
    break;

  case 28: /* LVALUEPROP: E '[' E ']'  */
#line 172 "mini_js.y"
                         { yyval.c = yyvsp[-3].c + yyvsp[-1].c; }
#line 1511 "y.tab.c"
    break;

  case 29: /* LVALUEPROP: E '.' ID  */
#line 173 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c; }
#line 1517 "y.tab.c"
    break;

  case 30: /* E: LVALUE '=' E  */
#line 176 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "="; }
#line 1523 "y.tab.c"
    break;

  case 31: /* E: LVALUEPROP '=' E  */
#line 177 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "[=]"; }
#line 1529 "y.tab.c"
    break;

  case 32: /* E: LVALUE MAIS_IGUAL E  */
#line 178 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[-2].c + "@" + yyvsp[0].c + "+" + "="; }
#line 1535 "y.tab.c"
    break;

  case 33: /* E: LVALUEPROP MAIS_IGUAL E  */
#line 179 "mini_js.y"
                            { yyval.c = yyvsp[-2].c + yyvsp[-2].c + "[@]" + yyvsp[0].c + "+" + "[=]"; }
#line 1541 "y.tab.c"
    break;

  case 34: /* E: LVALUE MAIS_MAIS  */
#line 180 "mini_js.y"
                          { yyval.c = yyvsp[-1].c + yyvsp[-1].c + "@" + "1" + "+" + "=" + "1" + "-"; }
#line 1547 "y.tab.c"
    break;

  case 35: /* E: E '+' E  */
#line 181 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "+"; }
#line 1553 "y.tab.c"
    break;

  case 36: /* E: E '-' E  */
#line 182 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "-"; }
#line 1559 "y.tab.c"
    break;

  case 37: /* E: E '*' E  */
#line 183 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "*"; }
#line 1565 "y.tab.c"
    break;

  case 38: /* E: E '/' E  */
#line 184 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "/"; }
#line 1571 "y.tab.c"
    break;

  case 39: /* E: E '%' E  */
#line 185 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "%"; }
#line 1577 "y.tab.c"
    break;

  case 40: /* E: E '<' E  */
#line 186 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "<"; }
#line 1583 "y.tab.c"
    break;

  case 41: /* E: E '>' E  */
#line 187 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + ">"; }
#line 1589 "y.tab.c"
    break;

  case 42: /* E: E IGUAL E  */
#line 188 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "=="; }
#line 1595 "y.tab.c"
    break;

  case 43: /* E: E DIF E  */
#line 189 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "!="; }
#line 1601 "y.tab.c"
    break;

  case 44: /* E: E ME_IG E  */
#line 190 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "<="; }
#line 1607 "y.tab.c"
    break;

  case 45: /* E: E MA_IG E  */
#line 191 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + ">="; }
#line 1613 "y.tab.c"
    break;

  case 46: /* E: E AND E  */
#line 192 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "&&"; }
#line 1619 "y.tab.c"
    break;

  case 47: /* E: E OR E  */
#line 193 "mini_js.y"
                          { yyval.c = yyvsp[-2].c + yyvsp[0].c + "||"; }
#line 1625 "y.tab.c"
    break;

  case 48: /* E: CDOUBLE  */
#line 194 "mini_js.y"
                          { yyval = yyvsp[0]; }
#line 1631 "y.tab.c"
    break;

  case 49: /* E: CINT  */
#line 195 "mini_js.y"
                          { yyval = yyvsp[0]; }
#line 1637 "y.tab.c"
    break;

  case 50: /* E: CSTRING  */
#line 196 "mini_js.y"
                          { yyval = yyvsp[0]; }
#line 1643 "y.tab.c"
    break;

  case 51: /* E: LVALUE  */
#line 197 "mini_js.y"
                          { yyval.c = yyvsp[0].c + "@"; }
#line 1649 "y.tab.c"
    break;

  case 52: /* E: LVALUEPROP  */
#line 198 "mini_js.y"
                          { yyval.c = yyvsp[0].c + "[@]"; }
#line 1655 "y.tab.c"
    break;

  case 53: /* E: '(' E ')'  */
#line 199 "mini_js.y"
                          { yyval.c = yyvsp[-1].c; }
#line 1661 "y.tab.c"
    break;

  case 54: /* E: '{' '}'  */
#line 200 "mini_js.y"
                          { yyval.c = {"{}"}; }
#line 1667 "y.tab.c"
    break;

  case 55: /* E: '[' ']'  */
#line 201 "mini_js.y"
                          { yyval.c = {"[]"}; }
#line 1673 "y.tab.c"
    break;


#line 1677 "y.tab.c"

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

#line 204 "mini_js.y"

// --- CÓDIGO FINAL (FUNÇÕES AUXILIARES) ---
#include "lex.yy.c"

vector<string> concatena( vector<string> a, vector<string> b ) { a.insert( a.end(), b.begin(), b.end() ); return a; }
vector<string> operator+( vector<string> a, vector<string> b ) { return concatena( a, b ); }
vector<string> operator+( vector<string> a, string b ) { a.push_back( b ); return a; }
vector<string> operator+( string a, vector<string> b ) { vector<string> v = {a}; v.insert(v.end(), b.begin(), b.end()); return v; }

void print( vector<string> codigo ) {
  for( const auto& s : codigo )
    cout << s << " ";
  cout << endl;
}

string gera_label( string prefixo ) {
  static int n = 0;
  return prefixo + "_" + to_string( ++n );
}

vector<string> resolve_enderecos( vector<string> entrada ) {
  map<string, int> tabela_labels;
  vector<string> saida;
  for( const auto& token : entrada ) {
    if ( !token.empty() && token[0] == ':' ) {
      tabela_labels[token.substr(1)] = saida.size();
    } else {
      saida.push_back(token);
    }
  }
  for (auto& token : saida) {
    if (tabela_labels.count(token)) {
      token = to_string(tabela_labels[token]);
    }
  }
  return saida;
}

void yyerror( const char* st ) {
  fprintf(stderr, "Erro de sintaxe próximo a '%s' na linha %d\n", yytext, linha);
  exit(1);
}

int main( int argc, char* argv[] ) {
  yyparse();
  return 0;
}
