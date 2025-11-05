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

map<string, int> symbolTable;
int linha = 1, coluna = 1; 

struct Atributos {
    vector<string> c;
    vector<string> params; 
    int linha = 0, coluna = 0;
    void clear() { c.clear(); params.clear(); } 
};

#define YYSTYPE Atributos

extern "C" int yylex();
int yyparse();
void yyerror(const char *);
extern char* yytext;

void declare_var(string name, int line) {
    if (symbolTable.count(name)) {
        fprintf(stderr, "Erro: a variável '%s' ja foi declarada na linha %d.\n", name.c_str(), symbolTable[name]);
        exit(1);
    }
    symbolTable[name] = line;
}

void check_var_exists(string name) {
    if (!symbolTable.count(name)) {
        fprintf(stderr, "Erro: a variável '%s' não foi declarada.\n", name.c_str());
        exit(1);
    }
}

vector<string> concatena( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, string b );
vector<string> operator+( string a, vector<string> b );
vector<string> resolve_enderecos( vector<string> entrada );
string gera_label( string prefixo );
void print( vector<string> codigo );
string use_label( string definicao );


#line 123 "mini_js.tab.c"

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
    CDOUBLE = 265,                 /* CDOUBLE  */
    CSTRING = 266,                 /* CSTRING  */
    CINT = 267,                    /* CINT  */
    AND = 268,                     /* AND  */
    OR = 269,                      /* OR  */
    ME_IG = 270,                   /* ME_IG  */
    MA_IG = 271,                   /* MA_IG  */
    DIF = 272,                     /* DIF  */
    IGUAL = 273,                   /* IGUAL  */
    MAIS_IGUAL = 274,              /* MAIS_IGUAL  */
    MAIS_MAIS = 275,               /* MAIS_MAIS  */
    IFX = 276,                     /* IFX  */
    FUNCTION = 277,                /* FUNCTION  */
    RETURN = 278,                  /* RETURN  */
    CONST = 279,                   /* CONST  */
    VAR = 280,                     /* VAR  */
    ASM = 281,                     /* ASM  */
    UMINUS = 282                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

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
  YYSYMBOL_CDOUBLE = 10,                   /* CDOUBLE  */
  YYSYMBOL_CSTRING = 11,                   /* CSTRING  */
  YYSYMBOL_CINT = 12,                      /* CINT  */
  YYSYMBOL_AND = 13,                       /* AND  */
  YYSYMBOL_OR = 14,                        /* OR  */
  YYSYMBOL_ME_IG = 15,                     /* ME_IG  */
  YYSYMBOL_MA_IG = 16,                     /* MA_IG  */
  YYSYMBOL_DIF = 17,                       /* DIF  */
  YYSYMBOL_IGUAL = 18,                     /* IGUAL  */
  YYSYMBOL_MAIS_IGUAL = 19,                /* MAIS_IGUAL  */
  YYSYMBOL_MAIS_MAIS = 20,                 /* MAIS_MAIS  */
  YYSYMBOL_IFX = 21,                       /* IFX  */
  YYSYMBOL_FUNCTION = 22,                  /* FUNCTION  */
  YYSYMBOL_RETURN = 23,                    /* RETURN  */
  YYSYMBOL_CONST = 24,                     /* CONST  */
  YYSYMBOL_VAR = 25,                       /* VAR  */
  YYSYMBOL_ASM = 26,                       /* ASM  */
  YYSYMBOL_27_ = 27,                       /* '='  */
  YYSYMBOL_28_ = 28,                       /* '<'  */
  YYSYMBOL_29_ = 29,                       /* '>'  */
  YYSYMBOL_30_ = 30,                       /* '+'  */
  YYSYMBOL_31_ = 31,                       /* '-'  */
  YYSYMBOL_32_ = 32,                       /* '*'  */
  YYSYMBOL_33_ = 33,                       /* '/'  */
  YYSYMBOL_34_ = 34,                       /* '%'  */
  YYSYMBOL_UMINUS = 35,                    /* UMINUS  */
  YYSYMBOL_36_ = 36,                       /* '['  */
  YYSYMBOL_37_ = 37,                       /* '.'  */
  YYSYMBOL_38_ = 38,                       /* '('  */
  YYSYMBOL_39_ = 39,                       /* ')'  */
  YYSYMBOL_40_ = 40,                       /* ';'  */
  YYSYMBOL_41_ = 41,                       /* '{'  */
  YYSYMBOL_42_ = 42,                       /* '}'  */
  YYSYMBOL_43_ = 43,                       /* ','  */
  YYSYMBOL_44_ = 44,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 45,                  /* $accept  */
  YYSYMBOL_S = 46,                         /* S  */
  YYSYMBOL_CMDs = 47,                      /* CMDs  */
  YYSYMBOL_CMD = 48,                       /* CMD  */
  YYSYMBOL_OPEN_CMD = 49,                  /* OPEN_CMD  */
  YYSYMBOL_CLOSED_CMD = 50,                /* CLOSED_CMD  */
  YYSYMBOL_OTHER_CMDS = 51,                /* OTHER_CMDS  */
  YYSYMBOL_52_1 = 52,                      /* @1  */
  YYSYMBOL_expression_statement = 53,      /* expression_statement  */
  YYSYMBOL_CMD_LET = 54,                   /* CMD_LET  */
  YYSYMBOL_CMD_WHILE = 55,                 /* CMD_WHILE  */
  YYSYMBOL_CMD_FOR = 56,                   /* CMD_FOR  */
  YYSYMBOL_for_init = 57,                  /* for_init  */
  YYSYMBOL_E_optional = 58,                /* E_optional  */
  YYSYMBOL_param_list = 59,                /* param_list  */
  YYSYMBOL_param_list_nonempty = 60,       /* param_list_nonempty  */
  YYSYMBOL_var_list = 61,                  /* var_list  */
  YYSYMBOL_var_decl = 62,                  /* var_decl  */
  YYSYMBOL_LVALUE = 63,                    /* LVALUE  */
  YYSYMBOL_LVALUEPROP = 64,                /* LVALUEPROP  */
  YYSYMBOL_E = 65                          /* E  */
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
#define YYFINAL  41
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   366

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  45
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  21
/* YYNRULES -- Number of rules.  */
#define YYNRULES  63
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  119

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   282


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
       2,     2,     2,     2,     2,     2,     2,    34,     2,     2,
      38,    39,    32,    30,    43,    31,    37,    33,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    40,
      28,    27,    29,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    36,     2,    44,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    41,     2,    42,     2,     2,     2,     2,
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
      25,    26,    35
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    77,    77,    80,    81,    82,    85,    86,    89,    95,
     103,   109,   112,   113,   114,   115,   116,   117,   118,   120,
     119,   150,   152,   155,   164,   174,   175,   178,   178,   180,
     181,   184,   185,   191,   192,   195,   200,   207,   214,   215,
     218,   219,   220,   221,   222,   223,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241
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
  "LET", "PRINT", "FOR", "WHILE", "CDOUBLE", "CSTRING", "CINT", "AND",
  "OR", "ME_IG", "MA_IG", "DIF", "IGUAL", "MAIS_IGUAL", "MAIS_MAIS", "IFX",
  "FUNCTION", "RETURN", "CONST", "VAR", "ASM", "'='", "'<'", "'>'", "'+'",
  "'-'", "'*'", "'/'", "'%'", "UMINUS", "'['", "'.'", "'('", "')'", "';'",
  "'{'", "'}'", "','", "']'", "$accept", "S", "CMDs", "CMD", "OPEN_CMD",
  "CLOSED_CMD", "OTHER_CMDS", "@1", "expression_statement", "CMD_LET",
  "CMD_WHILE", "CMD_FOR", "for_init", "E_optional", "param_list",
  "param_list_nonempty", "var_list", "var_decl", "LVALUE", "LVALUEPROP",
  "E", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-93)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     128,   -93,   -24,    14,   -19,   -18,   -93,   -93,   -93,    18,
     168,   -21,   168,   -93,    25,    30,   128,   -93,   -93,   -93,
     -93,   -93,   -15,   -93,   -93,   -12,   -14,   218,   168,     5,
     -93,    -4,   164,   168,    17,    15,   -27,   -93,   244,   -93,
      73,   -93,   -93,   -93,   168,   -93,   168,   168,   168,   168,
     168,   168,   168,    19,   168,   168,   168,   168,   168,   168,
     168,    57,   -93,   269,   168,    14,    14,    22,   -93,   319,
     294,    61,   -93,   -93,   319,   319,   319,   319,   157,   157,
     329,   329,   -93,   157,   157,    36,    36,   -27,   -27,   195,
     -93,   128,   319,   -93,   -93,   168,   128,   -93,    31,    28,
     -93,   -93,    69,    38,   -93,   -93,    83,   128,   168,    46,
     -93,   -93,   -93,    49,   128,   128,   113,   -93,   -93
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,    37,     0,     0,     0,     0,    55,    57,    56,     0,
       0,     0,     0,    14,     0,     0,     2,     5,     6,     7,
      11,    13,     0,    15,    16,    58,    59,     0,     0,    35,
      22,    34,    28,     0,     0,     0,    63,    62,     0,    61,
       0,     1,     3,    12,     0,    44,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    21,     0,     0,     0,     0,     0,    26,    27,
       0,    29,    60,    17,    42,    40,    43,    41,    52,    53,
      54,    51,    18,    49,    50,    45,    46,    47,    48,     0,
      39,     0,    36,    33,    25,    28,     0,    31,     0,    30,
      38,     8,     7,     0,    23,    19,     0,     0,    28,     0,
      32,     9,    10,     0,     4,     0,     0,    24,    20
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -93,   -93,   -13,   -16,   -17,   -89,   -93,   -93,   -93,   -93,
     -93,   -93,   -93,   -92,   -93,   -93,   -54,   -93,   -93,   -93,
      -6
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,    15,    16,    17,    18,    19,    20,   109,    21,    22,
      23,    24,    67,    68,    98,    99,    30,    31,    25,    26,
      27
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      42,    40,   102,   103,    36,    47,    38,    44,    45,    60,
      61,    93,    94,    48,    28,    46,   113,    29,   112,    32,
      33,    34,    63,    37,    42,    43,    69,    70,     1,     2,
      41,     3,    64,     4,     5,     6,     7,     8,    74,    65,
      75,    76,    77,    78,    79,    80,    81,     9,    83,    84,
      85,    86,    87,    88,    89,    71,    10,    39,    92,    82,
      90,    11,    95,    12,    97,    13,    14,    39,    58,    59,
     105,   106,    60,    61,   107,   101,     1,     2,   108,     3,
     104,     4,     5,     6,     7,     8,   110,   114,   115,    69,
     111,     0,     0,     0,     0,     9,     0,     0,     0,   117,
      42,   116,    69,     0,    10,     0,     0,     0,     0,    11,
       0,    12,     0,    13,    14,    73,     1,     2,     0,     3,
       0,     4,     5,     6,     7,     8,     0,     0,     0,     0,
       0,     1,     2,     0,     3,     9,     4,     5,     6,     7,
       8,     0,     0,     0,    10,     0,     0,     0,     0,    11,
       9,    12,     0,    13,    14,   118,     0,     0,     0,    10,
       0,     0,     0,     0,    11,     0,    12,     1,    13,    14,
      66,     1,    -1,    -1,     6,     7,     8,     0,     6,     7,
       8,     0,     0,     0,     0,    -1,    -1,    56,    57,    58,
      59,     0,     0,    60,    61,    10,     0,     0,     0,    10,
      11,     0,    12,     0,    11,    35,    12,     0,     0,    35,
      49,    50,    51,    52,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    54,    55,    56,    57,    58,    59,     0,
       0,    60,    61,    49,    50,    51,    52,     0,     0,   100,
       0,     0,     0,     0,    53,     0,    54,    55,    56,    57,
      58,    59,     0,     0,    60,    61,     0,     0,    62,    49,
      50,    51,    52,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    54,    55,    56,    57,    58,    59,     0,     0,
      60,    61,     0,    72,    49,    50,    51,    52,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    54,    55,    56,
      57,    58,    59,     0,     0,    60,    61,     0,    91,    49,
      50,    51,    52,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    54,    55,    56,    57,    58,    59,     0,     0,
      60,    61,     0,    96,    49,    50,    51,    52,     0,     0,
       0,     0,     0,     0,    49,    50,     0,    54,    55,    56,
      57,    58,    59,     0,     0,    60,    61,    54,    55,    56,
      57,    58,    59,     0,     0,    60,    61
};

static const yytype_int8 yycheck[] =
{
      16,    14,    91,    95,    10,    19,    12,    19,    20,    36,
      37,    65,    66,    27,    38,    27,   108,     3,   107,    38,
      38,     3,    28,    44,    40,    40,    32,    33,     3,     4,
       0,     6,    27,     8,     9,    10,    11,    12,    44,    43,
      46,    47,    48,    49,    50,    51,    52,    22,    54,    55,
      56,    57,    58,    59,    60,    38,    31,    42,    64,    40,
       3,    36,    40,    38,     3,    40,    41,    42,    32,    33,
      39,    43,    36,    37,     5,    91,     3,     4,    40,     6,
      96,     8,     9,    10,    11,    12,     3,    41,    39,    95,
     107,    -1,    -1,    -1,    -1,    22,    -1,    -1,    -1,   115,
     116,   114,   108,    -1,    31,    -1,    -1,    -1,    -1,    36,
      -1,    38,    -1,    40,    41,    42,     3,     4,    -1,     6,
      -1,     8,     9,    10,    11,    12,    -1,    -1,    -1,    -1,
      -1,     3,     4,    -1,     6,    22,     8,     9,    10,    11,
      12,    -1,    -1,    -1,    31,    -1,    -1,    -1,    -1,    36,
      22,    38,    -1,    40,    41,    42,    -1,    -1,    -1,    31,
      -1,    -1,    -1,    -1,    36,    -1,    38,     3,    40,    41,
       6,     3,    15,    16,    10,    11,    12,    -1,    10,    11,
      12,    -1,    -1,    -1,    -1,    28,    29,    30,    31,    32,
      33,    -1,    -1,    36,    37,    31,    -1,    -1,    -1,    31,
      36,    -1,    38,    -1,    36,    41,    38,    -1,    -1,    41,
      15,    16,    17,    18,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    28,    29,    30,    31,    32,    33,    -1,
      -1,    36,    37,    15,    16,    17,    18,    -1,    -1,    44,
      -1,    -1,    -1,    -1,    26,    -1,    28,    29,    30,    31,
      32,    33,    -1,    -1,    36,    37,    -1,    -1,    40,    15,
      16,    17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    28,    29,    30,    31,    32,    33,    -1,    -1,
      36,    37,    -1,    39,    15,    16,    17,    18,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    28,    29,    30,
      31,    32,    33,    -1,    -1,    36,    37,    -1,    39,    15,
      16,    17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    28,    29,    30,    31,    32,    33,    -1,    -1,
      36,    37,    -1,    39,    15,    16,    17,    18,    -1,    -1,
      -1,    -1,    -1,    -1,    15,    16,    -1,    28,    29,    30,
      31,    32,    33,    -1,    -1,    36,    37,    28,    29,    30,
      31,    32,    33,    -1,    -1,    36,    37
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     6,     8,     9,    10,    11,    12,    22,
      31,    36,    38,    40,    41,    46,    47,    48,    49,    50,
      51,    53,    54,    55,    56,    63,    64,    65,    38,     3,
      61,    62,    38,    38,     3,    41,    65,    44,    65,    42,
      47,     0,    48,    40,    19,    20,    27,    19,    27,    15,
      16,    17,    18,    26,    28,    29,    30,    31,    32,    33,
      36,    37,    40,    65,    27,    43,     6,    57,    58,    65,
      65,    38,    39,    42,    65,    65,    65,    65,    65,    65,
      65,    65,    40,    65,    65,    65,    65,    65,    65,    65,
       3,    39,    65,    61,    61,    40,    39,     3,    59,    60,
      44,    48,    50,    58,    48,    39,    43,     5,    40,    52,
       3,    49,    50,    58,    41,    39,    47,    48,    42
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    45,    46,    47,    47,    47,    48,    48,    49,    49,
      50,    50,    51,    51,    51,    51,    51,    51,    51,    52,
      51,    53,    54,    55,    56,    57,    57,    58,    58,    59,
      59,    60,    60,    61,    61,    62,    62,    63,    64,    64,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    65
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     1,     1,     1,     5,     7,
       7,     1,     2,     1,     1,     1,     1,     3,     3,     0,
       9,     2,     2,     5,     9,     2,     1,     1,     0,     0,
       1,     1,     3,     3,     1,     1,     3,     1,     4,     3,
       3,     3,     3,     3,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     1,     1,     1,     1,     1,
       3,     2,     2,     2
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
#line 77 "mini_js.y"
         { print( resolve_enderecos( yyvsp[0].c + "." ) ); }
#line 1360 "mini_js.tab.c"
    break;

  case 3: /* CMDs: CMDs CMD  */
#line 80 "mini_js.y"
                { yyval.c = yyvsp[-1].c + yyvsp[0].c; }
#line 1366 "mini_js.tab.c"
    break;

  case 8: /* OPEN_CMD: IF '(' E ')' CMD  */
#line 90 "mini_js.y"
         {
           string lbl_true_def = gera_label("if_true");
           string lbl_fim_def = gera_label("if_fim");
           yyval.c = yyvsp[-2].c + use_label(lbl_true_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_true_def + yyvsp[0].c + lbl_fim_def;
         }
#line 1376 "mini_js.tab.c"
    break;

  case 9: /* OPEN_CMD: IF '(' E ')' CLOSED_CMD ELSE OPEN_CMD  */
#line 96 "mini_js.y"
         {
           string lbl_true_def = gera_label("if_true");
           string lbl_fim_def = gera_label("if_fim");
           yyval.c = yyvsp[-4].c + use_label(lbl_true_def) + "?" + yyvsp[0].c + use_label(lbl_fim_def) + "#" + lbl_true_def + yyvsp[-2].c + lbl_fim_def;
         }
#line 1386 "mini_js.tab.c"
    break;

  case 10: /* CLOSED_CMD: IF '(' E ')' CLOSED_CMD ELSE CLOSED_CMD  */
#line 104 "mini_js.y"
           {
             string lbl_true_def = gera_label("if_true");
             string lbl_fim_def = gera_label("if_fim");
             yyval.c = yyvsp[-4].c + use_label(lbl_true_def) + "?" + yyvsp[0].c + use_label(lbl_fim_def) + "#" + lbl_true_def + yyvsp[-2].c + lbl_fim_def;
           }
#line 1396 "mini_js.tab.c"
    break;

  case 14: /* OTHER_CMDS: ';'  */
#line 114 "mini_js.y"
                          { yyval.c.clear(); }
#line 1402 "mini_js.tab.c"
    break;

  case 17: /* OTHER_CMDS: '{' CMDs '}'  */
#line 117 "mini_js.y"
                          { yyval.c = yyvsp[-1].c; }
#line 1408 "mini_js.tab.c"
    break;

  case 18: /* OTHER_CMDS: E ASM ';'  */
#line 118 "mini_js.y"
                       { yyval.c = yyvsp[-2].c + yyvsp[-1].c; }
#line 1414 "mini_js.tab.c"
    break;

  case 19: /* @1: %empty  */
#line 120 "mini_js.y"
            { // Mid-rule Action: Executa ANTES de ler o corpo '{ CMDs }'
            // 1. Declara o NOME da função no escopo EXTERNO.
            declare_var(yyvsp[-3].c[0], yyvsp[-3].linha);

            // 2. Prepara o código inicial para o corpo (que será salvo depois): Push Scope.
            //    (Usamos $$.c temporariamente para passar info para a ação final)
            yyval.c = {"<{"}; // <--- GERAMOS O PUSH_ESC AQUI

            // 3. Declara os PARÂMETROS DENTRO do novo escopo.
            //    declare_var opera no escopo mais interno (que acabamos de "criar").
            for (const string& param_name : yyvsp[-1].params) {
                declare_var(param_name, yyvsp[-3].linha); // Linha da função por enquanto
                // Nota: Ainda não geramos o código para copiar os argumentos.
            }
            // O novo escopo está ativo com os parâmetros declarados.
        }
#line 1435 "mini_js.tab.c"
    break;

  case 20: /* OTHER_CMDS: FUNCTION ID '(' param_list ')' @1 '{' CMDs '}'  */
#line 137 "mini_js.y"
        { // Ação Final: Executa DEPOIS de ler o corpo '{ CMDs }'
            // O $$.c que chega aqui ainda é o da mid-rule action (contém "<{").
            // $6.c contém o código gerado para o corpo da função (CMDs).

            // ---- AINDA SOMOS UM PLACEHOLDER PARA GERAÇÃO COMPLETA ----
            // A lógica de salvar o corpo ( $$.c + $6.c + ">" ) em 'funcoes_code'
            // e gerar o objeto-função aqui ainda NÃO está implementada.
            // Apenas limpamos para evitar que código incompleto vá para a saída.
            yyval.c.clear();
            // -----------------------------------------------------------
        }
#line 1451 "mini_js.tab.c"
    break;

  case 21: /* expression_statement: E ';'  */
#line 150 "mini_js.y"
                             { if(!yyvsp[-1].c.empty()) yyval.c = yyvsp[-1].c + "^"; }
#line 1457 "mini_js.tab.c"
    break;

  case 22: /* CMD_LET: LET var_list  */
#line 152 "mini_js.y"
                       { yyval = yyvsp[0]; }
#line 1463 "mini_js.tab.c"
    break;

  case 23: /* CMD_WHILE: WHILE '(' E ')' CMD  */
#line 156 "mini_js.y"
          {
            string lbl_cond_def = gera_label("while_cond");
            string lbl_body_def = gera_label("while_body");
            string lbl_fim_def = gera_label("while_fim");
            yyval.c = lbl_cond_def + yyvsp[-2].c + use_label(lbl_body_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_body_def + yyvsp[0].c + use_label(lbl_cond_def) + "#" + lbl_fim_def;
          }
#line 1474 "mini_js.tab.c"
    break;

  case 24: /* CMD_FOR: FOR '(' for_init ';' E_optional ';' E_optional ')' CMD  */
#line 165 "mini_js.y"
        {
          string lbl_test_def = gera_label("for_test");
          string lbl_body_def = gera_label("for_body");
          string lbl_fim_def = gera_label("for_fim");
          
          yyval.c = yyvsp[-6].c + use_label(lbl_test_def) + "#" + lbl_body_def + yyvsp[0].c + yyvsp[-2].c + "^" + lbl_test_def + yyvsp[-4].c + use_label(lbl_body_def) + "?" + lbl_fim_def;
        }
#line 1486 "mini_js.tab.c"
    break;

  case 25: /* for_init: LET var_list  */
#line 174 "mini_js.y"
                        { yyval = yyvsp[0]; }
#line 1492 "mini_js.tab.c"
    break;

  case 26: /* for_init: E_optional  */
#line 175 "mini_js.y"
                      { yyval.c = yyvsp[0].c + "^"; }
#line 1498 "mini_js.tab.c"
    break;

  case 28: /* E_optional: %empty  */
#line 178 "mini_js.y"
                        { yyval.c.clear(); }
#line 1504 "mini_js.tab.c"
    break;

  case 29: /* param_list: %empty  */
#line 180 "mini_js.y"
                                      { yyval.params.clear(); }
#line 1510 "mini_js.tab.c"
    break;

  case 30: /* param_list: param_list_nonempty  */
#line 181 "mini_js.y"
                                     { yyval = yyvsp[0]; }
#line 1516 "mini_js.tab.c"
    break;

  case 31: /* param_list_nonempty: ID  */
#line 184 "mini_js.y"
                                       { yyval.params.push_back(yyvsp[0].c[0]); }
#line 1522 "mini_js.tab.c"
    break;

  case 32: /* param_list_nonempty: param_list_nonempty ',' ID  */
#line 185 "mini_js.y"
                                                 {
                        yyval = yyvsp[-2]; // Pega a lista anterior
                        yyval.params.push_back(yyvsp[0].c[0]); // Adiciona o novo param
                      }
#line 1531 "mini_js.tab.c"
    break;

  case 33: /* var_list: var_decl ',' var_list  */
#line 191 "mini_js.y"
                                 { yyval.c = yyvsp[-2].c + yyvsp[0].c; }
#line 1537 "mini_js.tab.c"
    break;

  case 35: /* var_decl: ID  */
#line 196 "mini_js.y"
         {
           declare_var(yyvsp[0].c[0], yyvsp[0].linha);
           yyval.c = yyvsp[0].c + "&";
         }
#line 1546 "mini_js.tab.c"
    break;

  case 36: /* var_decl: ID '=' E  */
#line 201 "mini_js.y"
         {
           declare_var(yyvsp[-2].c[0], yyvsp[-2].linha);
           yyval.c = yyvsp[-2].c + "&" + yyvsp[-2].c + yyvsp[0].c + "=" + "^";
         }
#line 1555 "mini_js.tab.c"
    break;

  case 37: /* LVALUE: ID  */
#line 208 "mini_js.y"
       {
         check_var_exists(yyvsp[0].c[0]);
         yyval.c = yyvsp[0].c;
       }
#line 1564 "mini_js.tab.c"
    break;

  case 38: /* LVALUEPROP: E '[' E ']'  */
#line 214 "mini_js.y"
                         { yyval.c = yyvsp[-3].c + yyvsp[-1].c; }
#line 1570 "mini_js.tab.c"
    break;

  case 39: /* LVALUEPROP: E '.' ID  */
#line 215 "mini_js.y"
                        { yyval.c = yyvsp[-2].c + yyvsp[0].c; }
#line 1576 "mini_js.tab.c"
    break;

  case 40: /* E: LVALUE '=' E  */
#line 218 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "="; }
#line 1582 "mini_js.tab.c"
    break;

  case 41: /* E: LVALUEPROP '=' E  */
#line 219 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "[=]"; }
#line 1588 "mini_js.tab.c"
    break;

  case 42: /* E: LVALUE MAIS_IGUAL E  */
#line 220 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[-2].c + "@" + yyvsp[0].c + "+" + "="; }
#line 1594 "mini_js.tab.c"
    break;

  case 43: /* E: LVALUEPROP MAIS_IGUAL E  */
#line 221 "mini_js.y"
                            { yyval.c = yyvsp[-2].c + yyvsp[-2].c + "[@]" + yyvsp[0].c + "+" + "[=]"; }
#line 1600 "mini_js.tab.c"
    break;

  case 44: /* E: LVALUE MAIS_MAIS  */
#line 222 "mini_js.y"
                           { yyval.c = yyvsp[-1].c + "@" + yyvsp[-1].c + yyvsp[-1].c + "@" + "1" + "+" + "=" + "^"; }
#line 1606 "mini_js.tab.c"
    break;

  case 45: /* E: E '+' E  */
#line 223 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "+"; }
#line 1612 "mini_js.tab.c"
    break;

  case 46: /* E: E '-' E  */
#line 224 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "-"; }
#line 1618 "mini_js.tab.c"
    break;

  case 47: /* E: E '*' E  */
#line 225 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "*"; }
#line 1624 "mini_js.tab.c"
    break;

  case 48: /* E: E '/' E  */
#line 226 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "/"; }
#line 1630 "mini_js.tab.c"
    break;

  case 49: /* E: E '<' E  */
#line 227 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "<"; }
#line 1636 "mini_js.tab.c"
    break;

  case 50: /* E: E '>' E  */
#line 228 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + ">"; }
#line 1642 "mini_js.tab.c"
    break;

  case 51: /* E: E IGUAL E  */
#line 229 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "=="; }
#line 1648 "mini_js.tab.c"
    break;

  case 52: /* E: E ME_IG E  */
#line 230 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "<="; }
#line 1654 "mini_js.tab.c"
    break;

  case 53: /* E: E MA_IG E  */
#line 231 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + ">="; }
#line 1660 "mini_js.tab.c"
    break;

  case 54: /* E: E DIF E  */
#line 232 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[0].c + "!="; }
#line 1666 "mini_js.tab.c"
    break;

  case 55: /* E: CDOUBLE  */
#line 233 "mini_js.y"
                           { yyval.c = yyvsp[0].c; }
#line 1672 "mini_js.tab.c"
    break;

  case 56: /* E: CINT  */
#line 234 "mini_js.y"
                           { yyval.c = yyvsp[0].c; }
#line 1678 "mini_js.tab.c"
    break;

  case 57: /* E: CSTRING  */
#line 235 "mini_js.y"
                           { yyval.c = yyvsp[0].c; }
#line 1684 "mini_js.tab.c"
    break;

  case 58: /* E: LVALUE  */
#line 236 "mini_js.y"
                           { yyval.c = yyvsp[0].c + "@"; }
#line 1690 "mini_js.tab.c"
    break;

  case 59: /* E: LVALUEPROP  */
#line 237 "mini_js.y"
                           { yyval.c = yyvsp[0].c + "[@]"; }
#line 1696 "mini_js.tab.c"
    break;

  case 60: /* E: '(' E ')'  */
#line 238 "mini_js.y"
                           { yyval.c = yyvsp[-1].c; }
#line 1702 "mini_js.tab.c"
    break;

  case 61: /* E: '{' '}'  */
#line 239 "mini_js.y"
                           { yyval.c = vector<string>{"{}"}; }
#line 1708 "mini_js.tab.c"
    break;

  case 62: /* E: '[' ']'  */
#line 240 "mini_js.y"
                           { yyval.c = vector<string>{"[]"}; }
#line 1714 "mini_js.tab.c"
    break;

  case 63: /* E: '-' E  */
#line 241 "mini_js.y"
                           { yyval.c = vector<string>{"0"} + yyvsp[0].c + "-"; }
#line 1720 "mini_js.tab.c"
    break;


#line 1724 "mini_js.tab.c"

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

#line 244 "mini_js.y"


#include "lex.yy.c"

vector<string> concatena( vector<string> a, vector<string> b ) { a.insert( a.end(), b.begin(), b.end() ); return a; }
vector<string> operator+( vector<string> a, vector<string> b ) { return concatena( a, b ); }
vector<string> operator+( vector<string> a, string b ) { a.push_back( b ); return a; }
vector<string> operator+( string a, vector<string> b ) { return vector<string>{ a } + b; }

void print( vector<string> codigo ) {
    for( const auto& s : codigo )
        cout << s << " ";
    cout << endl;
}

string gera_label( string prefixo ) {
    static int n = 0;
    return prefixo + "_" + to_string( ++n ) + ":";
}

string use_label( string definicao ) {
    return definicao.substr(0, definicao.length() - 1);
}

vector<string> resolve_enderecos( vector<string> entrada ) {
    map<string, int> tabela_labels;
    vector<string> saida;

    for( const auto& token : entrada ) {
        if ( !token.empty() && token.back() == ':' ) {
            // Mapeia o nome do label (sem o ':') para o endereço atual
            tabela_labels[token.substr(0, token.length() - 1)] = saida.size();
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
    fprintf(stderr, "Erro de sintaxe na linha %d, coluna %d perto de '%s'\n", linha, coluna, yytext);
    exit(1);
}

int main( int argc, char* argv[] ) {
    yyparse();
    return 0;
}
