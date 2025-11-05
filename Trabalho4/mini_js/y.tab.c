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
#include <sstream>
#include <iterator>
#include <algorithm> 

using namespace std;

vector<map<string, int>> symbolTableStack = { {} }; 
string current_decl_kind; 
vector<string> funcoes_code; 
int linha = 1, coluna = 1; 

string gera_temp( string nome ) {
static int t = 0;
return string("temp_") + nome + to_string(++t);
}

void initializeSymbolTable() {
    symbolTableStack.push_back({});
}

struct Atributos {
vector<string> c;
vector<string> params;
int linha = 0;
int coluna = 0;
vector<string> esq;
vector<string> dir;
void clear() { 
c.clear(); 
params.clear(); 
esq.clear(); 
dir.clear(); 
linha = 0;
coluna = 0;
}
};

#define YYSTYPE Atributos

extern "C" int yylex();
int yyparse();
void yyerror(const char *);
extern char* yytext;

void declare_var(string name, int line) {
    map<string, int>& currentScope = symbolTableStack.back();
    if (currentScope.count(name)) {
        if (current_decl_kind != "var") {
           fprintf(stderr, "Erro: a variável '%s' já foi declarada na linha %d.\n", name.c_str(), currentScope[name]);
           exit(1);
        }
        currentScope[name] = line;
        return;
    }
    currentScope[name] = line;
}

void check_var_exists(string name) {
    if (symbolTableStack.empty()) {
        fprintf(stderr, "Erro interno: Pilha de escopos vazia!\n");
        exit(1);
    }
    for (int i = symbolTableStack.size() - 1; i >= 0; --i) {
        if (symbolTableStack[i].count(name)) {
            return;
        }
    }
    fprintf(stderr, "Erro: a variável '%s' não foi declarada.\n", name.c_str());
    exit(1);
}

vector<string> concatena( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, string b );
vector<string> operator+( string a, vector<string> b );
vector<string> resolve_enderecos( vector<string> entrada );
string gera_label( string prefixo );
void print( vector<string> codigo );
string use_label( string definicao );
vector<int> alinhamento_return;

string trim( string s, const char* t = " \t\n\r\f\v" ) {
  s.erase(0, s.find_first_not_of(t));
  s.erase(s.find_last_not_of(t) + 1);
  return s;
}

vector<string> tokeniza(const string& s) {
    vector<string> tokens;
    stringstream ss(s);
    string token;
    bool ignora_undefined = false; 

    while (ss >> token) {
        if (ignora_undefined && token == "undefined") {
            ignora_undefined = false; 
            continue; 
        }
        if (token == "#") {
            ignora_undefined = true;
        } else {
            ignora_undefined = false; 
        }
        tokens.push_back(token);
    }
    return tokens;
}


#line 187 "y.tab.c"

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
    TRUE = 282,                    /* TRUE  */
    FALSE = 283,                   /* FALSE  */
    MENOS_MENOS = 284,             /* MENOS_MENOS  */
    PRE_INC = 285,                 /* PRE_INC  */
    PRE_DEC = 286,                 /* PRE_DEC  */
    UMINUS = 287                   /* UMINUS  */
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
#define CDOUBLE 265
#define CSTRING 266
#define CINT 267
#define AND 268
#define OR 269
#define ME_IG 270
#define MA_IG 271
#define DIF 272
#define IGUAL 273
#define MAIS_IGUAL 274
#define MAIS_MAIS 275
#define IFX 276
#define FUNCTION 277
#define RETURN 278
#define CONST 279
#define VAR 280
#define ASM 281
#define TRUE 282
#define FALSE 283
#define MENOS_MENOS 284
#define PRE_INC 285
#define PRE_DEC 286
#define UMINUS 287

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
  YYSYMBOL_TRUE = 27,                      /* TRUE  */
  YYSYMBOL_FALSE = 28,                     /* FALSE  */
  YYSYMBOL_MENOS_MENOS = 29,               /* MENOS_MENOS  */
  YYSYMBOL_PRE_INC = 30,                   /* PRE_INC  */
  YYSYMBOL_PRE_DEC = 31,                   /* PRE_DEC  */
  YYSYMBOL_32_ = 32,                       /* '='  */
  YYSYMBOL_33_ = 33,                       /* '<'  */
  YYSYMBOL_34_ = 34,                       /* '>'  */
  YYSYMBOL_35_ = 35,                       /* '+'  */
  YYSYMBOL_36_ = 36,                       /* '-'  */
  YYSYMBOL_37_ = 37,                       /* '*'  */
  YYSYMBOL_38_ = 38,                       /* '/'  */
  YYSYMBOL_39_ = 39,                       /* '%'  */
  YYSYMBOL_UMINUS = 40,                    /* UMINUS  */
  YYSYMBOL_41_ = 41,                       /* '['  */
  YYSYMBOL_42_ = 42,                       /* '.'  */
  YYSYMBOL_43_ = 43,                       /* '('  */
  YYSYMBOL_44_ = 44,                       /* ')'  */
  YYSYMBOL_45_ = 45,                       /* ';'  */
  YYSYMBOL_46_ = 46,                       /* '{'  */
  YYSYMBOL_47_ = 47,                       /* '}'  */
  YYSYMBOL_48_ = 48,                       /* ','  */
  YYSYMBOL_49_ = 49,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 50,                  /* $accept  */
  YYSYMBOL_S = 51,                         /* S  */
  YYSYMBOL_CMDs = 52,                      /* CMDs  */
  YYSYMBOL_CMD = 53,                       /* CMD  */
  YYSYMBOL_54_1 = 54,                      /* $@1  */
  YYSYMBOL_55_2 = 55,                      /* @2  */
  YYSYMBOL_expression_statement = 56,      /* expression_statement  */
  YYSYMBOL_declaration_statement = 57,     /* declaration_statement  */
  YYSYMBOL_58_3 = 58,                      /* $@3  */
  YYSYMBOL_59_4 = 59,                      /* $@4  */
  YYSYMBOL_60_5 = 60,                      /* $@5  */
  YYSYMBOL_for_init = 61,                  /* for_init  */
  YYSYMBOL_E_optional = 62,                /* E_optional  */
  YYSYMBOL_param_list = 63,                /* param_list  */
  YYSYMBOL_param_list_nonempty = 64,       /* param_list_nonempty  */
  YYSYMBOL_param_decl = 65,                /* param_decl  */
  YYSYMBOL_arg_list = 66,                  /* arg_list  */
  YYSYMBOL_arg_list_nonempty = 67,         /* arg_list_nonempty  */
  YYSYMBOL_var_list = 68,                  /* var_list  */
  YYSYMBOL_var_decl = 69,                  /* var_decl  */
  YYSYMBOL_LVALUE = 70,                    /* LVALUE  */
  YYSYMBOL_LVALUEPROP = 71,                /* LVALUEPROP  */
  YYSYMBOL_E = 72                          /* E  */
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
#define YYFINAL  50
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   534

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  50
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  23
/* YYNRULES -- Number of rules.  */
#define YYNRULES  88
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  160

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   287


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
       2,     2,     2,     2,     2,     2,     2,    39,     2,     2,
      43,    44,    37,    35,    48,    36,    42,    38,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    45,
      33,    32,    34,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    41,     2,    49,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    46,     2,    47,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    31,    40
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   144,   144,   150,   151,   152,   155,   161,   167,   174,
     181,   182,   183,   185,   184,   196,   198,   208,   221,   219,
     308,   314,   314,   315,   315,   316,   316,   319,   320,   323,
     323,   325,   326,   327,   330,   331,   339,   345,   352,   353,
     354,   357,   361,   369,   370,   373,   384,   396,   401,   402,
     403,   404,   405,   406,   409,   410,   412,   413,   424,   425,
     426,   436,   447,   449,   452,   462,   473,   474,   475,   476,
     477,   478,   479,   480,   481,   482,   483,   484,   485,   486,
     487,   488,   489,   490,   491,   492,   493,   494,   495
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
  "FUNCTION", "RETURN", "CONST", "VAR", "ASM", "TRUE", "FALSE",
  "MENOS_MENOS", "PRE_INC", "PRE_DEC", "'='", "'<'", "'>'", "'+'", "'-'",
  "'*'", "'/'", "'%'", "UMINUS", "'['", "'.'", "'('", "')'", "';'", "'{'",
  "'}'", "','", "']'", "$accept", "S", "CMDs", "CMD", "$@1", "@2",
  "expression_statement", "declaration_statement", "$@3", "$@4", "$@5",
  "for_init", "E_optional", "param_list", "param_list_nonempty",
  "param_decl", "arg_list", "arg_list_nonempty", "var_list", "var_decl",
  "LVALUE", "LVALUEPROP", "E", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-122)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     180,  -122,   -23,  -122,   -18,   -17,  -122,  -122,  -122,   254,
      24,   207,  -122,  -122,  -122,  -122,   254,   254,   -13,   254,
    -122,    -7,    41,   180,  -122,  -122,  -122,   490,   492,   327,
     254,    39,   227,   254,    -7,   490,   492,   425,     1,  -122,
     340,    39,    39,   490,   492,   -24,  -122,   371,  -122,   180,
    -122,  -122,   254,  -122,  -122,   254,   254,    47,   254,  -122,
    -122,   254,   254,    48,   254,   254,   254,   254,     9,   254,
     254,   254,   254,   254,   254,   254,   254,    56,   254,  -122,
     383,    36,    25,    23,    39,    27,  -122,   425,   413,    70,
    -122,    30,    31,  -122,    74,   425,   425,    -4,  -122,   425,
     425,   269,  -122,   454,   454,   465,   465,  -122,   454,   454,
     111,   111,   -24,   -24,   -24,   298,  -122,    35,    33,   425,
     180,   254,  -122,    39,  -122,   254,   180,    57,    44,    42,
    -122,  -122,  -122,  -122,  -122,  -122,  -122,  -122,   254,    86,
     425,  -122,    50,  -122,   254,  -122,    70,   425,   180,   254,
     425,    46,  -122,  -122,    49,   180,   180,   135,  -122,  -122
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,    47,     0,    21,     0,     0,    77,    79,    78,     0,
       0,     0,    23,    25,    80,    81,     0,     0,     0,     0,
      12,    13,     0,     2,     5,    11,    10,    82,    83,     0,
       0,     0,    30,     0,     0,    58,    60,     0,     0,    17,
       0,     0,     0,    59,    61,    87,    86,     0,    85,     4,
       1,     3,     0,    62,    63,     0,     0,     0,     0,    64,
      65,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    38,    20,
       0,    45,     0,    44,     0,     0,    28,    29,     0,    31,
      16,     0,     0,    84,     0,    56,    54,     0,    49,    57,
      55,     0,    51,    74,    75,    76,    73,    15,    71,    72,
      66,    67,    68,    69,    70,     0,    53,     0,    39,    41,
       0,     0,    22,     0,    27,    30,     0,    36,     0,    32,
      34,    24,    26,    14,    48,    50,    52,    88,    40,     6,
      46,    43,     0,     8,     0,    18,    33,    42,     0,    30,
      37,     0,    35,     7,     0,     4,     0,     0,     9,    19
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -122,  -122,   -48,   -20,  -122,  -122,  -122,  -122,  -122,  -122,
    -122,  -122,  -121,  -122,  -122,   -42,  -122,  -122,   -36,  -122,
       0,     6,    -9
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    22,    23,    24,    49,   151,    25,    26,    31,    41,
      42,    85,    86,   128,   129,   130,   117,   118,    82,    83,
      27,    28,    29
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      37,    94,    40,    51,   142,    91,    92,    37,    45,    35,
      47,    64,    65,    66,    67,    36,    43,    76,    77,    78,
      30,    80,    44,    87,    88,    32,    33,    38,   154,    69,
      70,    71,    72,    73,    74,    75,    46,    76,    77,    78,
      48,    50,    81,    95,    89,   134,    96,    97,   124,    99,
      98,   102,   100,   101,   107,   103,   104,   105,   106,   116,
     108,   109,   110,   111,   112,   113,   114,   115,   121,   119,
     122,   123,   125,   127,    51,   131,   132,     1,     2,   137,
       3,   138,     4,     5,     6,     7,     8,   141,   145,   144,
     146,   148,   155,   156,     9,   149,    10,    11,    12,    13,
     139,    14,    15,    16,   152,     0,   143,   157,     0,     0,
      17,     0,   140,     0,     0,    18,    87,    19,     0,    20,
      21,   133,     0,     0,     0,     0,     0,     0,   153,   147,
       0,     0,     0,     0,     0,   150,   158,    51,     1,     2,
      87,     3,     0,     4,     5,     6,     7,     8,    73,    74,
      75,     0,    76,    77,    78,     9,     0,    10,    11,    12,
      13,     0,    14,    15,    16,     0,     0,     0,     0,     0,
       0,    17,     0,     0,     0,     0,    18,     0,    19,     0,
      20,    21,   159,     1,     2,     0,     3,     0,     4,     5,
       6,     7,     8,     0,     0,     0,     0,     0,     0,     0,
       9,     0,    10,    11,    12,    13,     0,    14,    15,    16,
       1,     0,     0,     0,     0,     0,    17,     6,     7,     8,
       0,    18,     0,    19,     0,    20,    21,     9,     0,     0,
       1,     0,     0,    84,    14,    15,    16,     6,     7,     8,
       0,     0,     0,    17,     0,     0,     0,     9,    18,     0,
      19,     0,    39,    34,    14,    15,    16,     1,     0,     0,
       0,     0,     0,    17,     6,     7,     8,     0,    18,     0,
      19,     0,     0,    34,     9,     0,     0,     0,     0,     0,
       0,    14,    15,    16,    64,    65,    66,    67,     0,     0,
      17,     0,     0,     0,     0,    18,     0,    19,     0,     0,
      34,     0,    69,    70,    71,    72,    73,    74,    75,     0,
      76,    77,    78,    64,    65,    66,    67,     0,   135,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    69,    70,    71,    72,    73,    74,    75,     0,    76,
      77,    78,    64,    65,    66,    67,     0,   136,     0,     0,
       0,     0,     0,    68,     0,    64,    65,    66,    67,     0,
      69,    70,    71,    72,    73,    74,    75,     0,    76,    77,
      78,     0,    79,    69,    70,    71,    72,    73,    74,    75,
       0,    76,    77,    78,     0,    90,    64,    65,    66,    67,
       0,     0,     0,     0,     0,     0,     0,     0,    64,    65,
      66,    67,     0,     0,    69,    70,    71,    72,    73,    74,
      75,     0,    76,    77,    78,    93,    69,    70,    71,    72,
      73,    74,    75,     0,    76,    77,    78,   120,    64,    65,
      66,    67,     0,     0,     0,     0,     0,     0,     0,     0,
      64,    65,    66,    67,     0,     0,    69,    70,    71,    72,
      73,    74,    75,     0,    76,    77,    78,   126,    69,    70,
      71,    72,    73,    74,    75,     0,    76,    77,    78,    -1,
      -1,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      64,    65,     0,     0,     0,     0,     0,    -1,    -1,    71,
      72,    73,    74,    75,     0,    76,    77,    78,    69,    70,
      71,    72,    73,    74,    75,     0,    76,    77,    78,    52,
      53,    58,    59,     0,     0,     0,     0,     0,     0,    54,
       0,    60,    55,     0,    61,     0,     0,     0,     0,     0,
       0,    56,    57,    62,    63
};

static const yytype_int16 yycheck[] =
{
       9,    49,    11,    23,   125,    41,    42,    16,    17,     9,
      19,    15,    16,    17,    18,     9,    16,    41,    42,    43,
      43,    30,    16,    32,    33,    43,    43,     3,   149,    33,
      34,    35,    36,    37,    38,    39,    49,    41,    42,    43,
      47,     0,     3,    52,    43,    49,    55,    56,    84,    58,
       3,     3,    61,    62,    45,    64,    65,    66,    67,     3,
      69,    70,    71,    72,    73,    74,    75,    76,    32,    78,
      45,    48,    45,     3,    94,    45,    45,     3,     4,    44,
       6,    48,     8,     9,    10,    11,    12,   123,    44,    32,
      48,     5,    46,    44,    20,    45,    22,    23,    24,    25,
     120,    27,    28,    29,   146,    -1,   126,   155,    -1,    -1,
      36,    -1,   121,    -1,    -1,    41,   125,    43,    -1,    45,
      46,    47,    -1,    -1,    -1,    -1,    -1,    -1,   148,   138,
      -1,    -1,    -1,    -1,    -1,   144,   156,   157,     3,     4,
     149,     6,    -1,     8,     9,    10,    11,    12,    37,    38,
      39,    -1,    41,    42,    43,    20,    -1,    22,    23,    24,
      25,    -1,    27,    28,    29,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    -1,    -1,    -1,    -1,    41,    -1,    43,    -1,
      45,    46,    47,     3,     4,    -1,     6,    -1,     8,     9,
      10,    11,    12,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      20,    -1,    22,    23,    24,    25,    -1,    27,    28,    29,
       3,    -1,    -1,    -1,    -1,    -1,    36,    10,    11,    12,
      -1,    41,    -1,    43,    -1,    45,    46,    20,    -1,    -1,
       3,    -1,    -1,     6,    27,    28,    29,    10,    11,    12,
      -1,    -1,    -1,    36,    -1,    -1,    -1,    20,    41,    -1,
      43,    -1,    45,    46,    27,    28,    29,     3,    -1,    -1,
      -1,    -1,    -1,    36,    10,    11,    12,    -1,    41,    -1,
      43,    -1,    -1,    46,    20,    -1,    -1,    -1,    -1,    -1,
      -1,    27,    28,    29,    15,    16,    17,    18,    -1,    -1,
      36,    -1,    -1,    -1,    -1,    41,    -1,    43,    -1,    -1,
      46,    -1,    33,    34,    35,    36,    37,    38,    39,    -1,
      41,    42,    43,    15,    16,    17,    18,    -1,    49,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    33,    34,    35,    36,    37,    38,    39,    -1,    41,
      42,    43,    15,    16,    17,    18,    -1,    49,    -1,    -1,
      -1,    -1,    -1,    26,    -1,    15,    16,    17,    18,    -1,
      33,    34,    35,    36,    37,    38,    39,    -1,    41,    42,
      43,    -1,    45,    33,    34,    35,    36,    37,    38,    39,
      -1,    41,    42,    43,    -1,    45,    15,    16,    17,    18,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    15,    16,
      17,    18,    -1,    -1,    33,    34,    35,    36,    37,    38,
      39,    -1,    41,    42,    43,    44,    33,    34,    35,    36,
      37,    38,    39,    -1,    41,    42,    43,    44,    15,    16,
      17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      15,    16,    17,    18,    -1,    -1,    33,    34,    35,    36,
      37,    38,    39,    -1,    41,    42,    43,    44,    33,    34,
      35,    36,    37,    38,    39,    -1,    41,    42,    43,    15,
      16,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      15,    16,    -1,    -1,    -1,    -1,    -1,    33,    34,    35,
      36,    37,    38,    39,    -1,    41,    42,    43,    33,    34,
      35,    36,    37,    38,    39,    -1,    41,    42,    43,    19,
      20,    19,    20,    -1,    -1,    -1,    -1,    -1,    -1,    29,
      -1,    29,    32,    -1,    32,    -1,    -1,    -1,    -1,    -1,
      -1,    41,    42,    41,    42
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     6,     8,     9,    10,    11,    12,    20,
      22,    23,    24,    25,    27,    28,    29,    36,    41,    43,
      45,    46,    51,    52,    53,    56,    57,    70,    71,    72,
      43,    58,    43,    43,    46,    70,    71,    72,     3,    45,
      72,    59,    60,    70,    71,    72,    49,    72,    47,    54,
       0,    53,    19,    20,    29,    32,    41,    42,    19,    20,
      29,    32,    41,    42,    15,    16,    17,    18,    26,    33,
      34,    35,    36,    37,    38,    39,    41,    42,    43,    45,
      72,     3,    68,    69,     6,    61,    62,    72,    72,    43,
      45,    68,    68,    44,    52,    72,    72,    72,     3,    72,
      72,    72,     3,    72,    72,    72,    72,    45,    72,    72,
      72,    72,    72,    72,    72,    72,     3,    66,    67,    72,
      44,    32,    45,    48,    68,    45,    44,     3,    63,    64,
      65,    45,    45,    47,    49,    49,    49,    44,    48,    53,
      72,    68,    62,    53,    32,    44,    48,    72,     5,    45,
      72,    55,    65,    53,    62,    46,    44,    52,    53,    47
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    50,    51,    52,    52,    52,    53,    53,    53,    53,
      53,    53,    53,    54,    53,    53,    53,    53,    55,    53,
      56,    58,    57,    59,    57,    60,    57,    61,    61,    62,
      62,    63,    63,    63,    64,    64,    65,    65,    66,    66,
      66,    67,    67,    68,    68,    69,    69,    70,    71,    71,
      71,    71,    71,    71,    72,    72,    72,    72,    72,    72,
      72,    72,    72,    72,    72,    72,    72,    72,    72,    72,
      72,    72,    72,    72,    72,    72,    72,    72,    72,    72,
      72,    72,    72,    72,    72,    72,    72,    72,    72
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     1,     5,     7,     5,     9,
       1,     1,     1,     0,     4,     3,     3,     2,     0,     9,
       2,     0,     4,     0,     4,     0,     4,     2,     1,     1,
       0,     0,     1,     2,     1,     3,     1,     3,     0,     1,
       2,     1,     3,     3,     1,     1,     3,     1,     4,     3,
       4,     3,     4,     3,     3,     3,     3,     3,     2,     2,
       2,     2,     2,     2,     2,     2,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     1,     1,     1,
       1,     1,     1,     1,     3,     2,     2,     2,     4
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
#line 144 "mini_js.y"
         { 
        vector<string> final_code = yyvsp[0].c + "." + funcoes_code;
        print( resolve_enderecos( final_code ) ); 
    }
#line 1527 "y.tab.c"
    break;

  case 3: /* CMDs: CMDs CMD  */
#line 150 "mini_js.y"
                { yyval.c = yyvsp[-1].c + yyvsp[0].c; }
#line 1533 "y.tab.c"
    break;

  case 6: /* CMD: IF '(' E ')' CMD  */
#line 156 "mini_js.y"
    {
        string lbl_true_def = gera_label("if_true");
        string lbl_fim_def = gera_label("if_fim");
        yyval.c = yyvsp[-2].c + use_label(lbl_true_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_true_def + yyvsp[0].c + lbl_fim_def;
    }
#line 1543 "y.tab.c"
    break;

  case 7: /* CMD: IF '(' E ')' CMD ELSE CMD  */
#line 162 "mini_js.y"
    {
        string lbl_true_def = gera_label("if_true");
        string lbl_fim_def = gera_label("if_fim");
        yyval.c = yyvsp[-4].c + use_label(lbl_true_def) + "?" + yyvsp[0].c + use_label(lbl_fim_def) + "#" + lbl_true_def + yyvsp[-2].c + lbl_fim_def;
    }
#line 1553 "y.tab.c"
    break;

  case 8: /* CMD: WHILE '(' E ')' CMD  */
#line 168 "mini_js.y"
    {
        string lbl_cond_def = gera_label("while_cond");
        string lbl_body_def = gera_label("while_body");
        string lbl_fim_def = gera_label("while_fim");
        yyval.c = lbl_cond_def + yyvsp[-2].c + use_label(lbl_body_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_body_def + yyvsp[0].c + use_label(lbl_cond_def) + "#" + lbl_fim_def;
    }
#line 1564 "y.tab.c"
    break;

  case 9: /* CMD: FOR '(' for_init ';' E_optional ';' E_optional ')' CMD  */
#line 175 "mini_js.y"
    {
        string lbl_test_def = gera_label("for_test");
        string lbl_body_def = gera_label("for_body");
        string lbl_fim_def = gera_label("for_fim");
        yyval.c = yyvsp[-6].c + use_label(lbl_test_def) + "#" + lbl_body_def + yyvsp[0].c + yyvsp[-2].c + "^" + lbl_test_def + yyvsp[-4].c + use_label(lbl_body_def) + "?" + lbl_fim_def;
    }
#line 1575 "y.tab.c"
    break;

  case 10: /* CMD: declaration_statement  */
#line 181 "mini_js.y"
                               { yyval = yyvsp[0]; }
#line 1581 "y.tab.c"
    break;

  case 11: /* CMD: expression_statement  */
#line 182 "mini_js.y"
                               { yyval = yyvsp[0]; }
#line 1587 "y.tab.c"
    break;

  case 12: /* CMD: ';'  */
#line 183 "mini_js.y"
                             { yyval.c.clear(); }
#line 1593 "y.tab.c"
    break;

  case 13: /* $@1: %empty  */
#line 185 "mini_js.y"
    {
        symbolTableStack.push_back({});
        if (!alinhamento_return.empty()) alinhamento_return.back()++;
    }
#line 1602 "y.tab.c"
    break;

  case 14: /* CMD: '{' $@1 CMDs '}'  */
#line 190 "mini_js.y"
        {
        symbolTableStack.pop_back(); 
        if (!alinhamento_return.empty()) alinhamento_return.back()--;
        yyval.c = "<{" + yyvsp[-1].c + "}>"; 
    }
#line 1612 "y.tab.c"
    break;

  case 15: /* CMD: E ASM ';'  */
#line 196 "mini_js.y"
                { yyval.c = yyvsp[-2].c + yyvsp[-1].c; }
#line 1618 "y.tab.c"
    break;

  case 16: /* CMD: RETURN E ';'  */
#line 199 "mini_js.y"
    {
        if (alinhamento_return.empty()) {  
            cerr << "Erro: 'return' fora de função." << endl; 
            exit(1); 
        }
        vector<string> pops;
        for (int i = 0; i < alinhamento_return.back(); ++i) pops = pops + "}>";  
        yyval.c = yyvsp[-1].c + "'&retorno'" + "@" + pops + "~"; 
    }
#line 1632 "y.tab.c"
    break;

  case 17: /* CMD: RETURN ';'  */
#line 209 "mini_js.y"
    {
        if (alinhamento_return.empty()) {  
            cerr << "Erro: 'return' fora de função." << endl; 
            exit(1); 
    }
        vector<string> pops;
        for (int i = 0; i < alinhamento_return.back(); ++i) pops = pops + "}>";  
        yyval.c = vector<string>{"undefined"} + "@" + "'&retorno'" + "@" + pops + "~";  
    }
#line 1646 "y.tab.c"
    break;

  case 18: /* @2: %empty  */
#line 221 "mini_js.y"
      { 
          current_decl_kind = "var"; 
          declare_var(yyvsp[-3].c[0], yyvsp[-3].linha); 
          string func_body_label_def = gera_label(yyvsp[-3].c[0] + yyvsp[-3].c[0]);           
          symbolTableStack.push_back({}); 
          alinhamento_return.push_back(0);
          yyval.c.clear();
          yyval.c.push_back(func_body_label_def); 
          yyval.c.insert(yyval.c.end(), yyvsp[-1].c.begin(), yyvsp[-1].c.end());          
          yyval.params = yyvsp[-1].params; 
          for (const string& param_name : yyvsp[-1].params) {
              declare_var(param_name, yyvsp[-3].linha); 
          }
      }
#line 1665 "y.tab.c"
    break;

  case 19: /* CMD: FUNCTION ID '(' param_list ')' @2 '{' CMDs '}'  */
#line 236 "mini_js.y"
      { 
          string func_body_label_def = yyvsp[-3].c[0]; 
          vector<string> nomes_params = yyvsp[-3].params; 
          vector<string> default_codes;
          default_codes.insert(default_codes.end(), yyvsp[-3].c.begin() + 1, yyvsp[-3].c.end());
          vector<string> codigo_corpo_cmds = yyvsp[-1].c; 
          vector<string> final_body_code;
          final_body_code.push_back(use_label(func_body_label_def) + yyvsp[-7].c[0] + ":"); 
          int code_idx = 0;
          for(int i = 0; i < nomes_params.size(); ++i) {
              string param_name = nomes_params[i];
              final_body_code.push_back(param_name); final_body_code.push_back("&");
              final_body_code.push_back(param_name);
              final_body_code.push_back("arguments"); final_body_code.push_back("@");
              final_body_code.push_back(to_string(i));
              final_body_code.push_back("[@]"); 
              final_body_code.push_back("=");
              final_body_code.push_back("^"); 
              if (code_idx >= default_codes.size()) continue;
              
              if (default_codes[code_idx] == "%%NO_DEFAULT%%") {
                  code_idx+=2;
              }
              else{
                string lbl_default_def = gera_label("param_default");
              string lbl_fim_def = gera_label("param_fim");
              final_body_code.push_back(param_name); final_body_code.push_back("@");
              final_body_code.push_back("undefined"); final_body_code.push_back("@");
              final_body_code.push_back("==");
              final_body_code.push_back(use_label(lbl_default_def)); 
              final_body_code.push_back("?");
              final_body_code.push_back(use_label(lbl_fim_def)); 
              final_body_code.push_back("#");
              final_body_code.push_back(lbl_default_def); 
              int default_code_start_index = final_body_code.size();
              while (code_idx < default_codes.size() && default_codes[code_idx] != "%%END_DEFAULT%%") {
                  final_body_code.push_back(default_codes[code_idx]);
                  code_idx++;
              }
              code_idx++; 

              final_body_code.insert(final_body_code.begin() + default_code_start_index, param_name);
              final_body_code.push_back("="); 
              final_body_code.push_back("^");
              
              final_body_code.push_back(lbl_fim_def); 
          }
              }
          final_body_code.insert(final_body_code.end(), codigo_corpo_cmds.begin(), codigo_corpo_cmds.end());
          final_body_code.push_back("undefined"); final_body_code.push_back("@");
          final_body_code.push_back("'&retorno'"); final_body_code.push_back("@");
          final_body_code.push_back("~");

          alinhamento_return.pop_back();
          symbolTableStack.pop_back(); 
          funcoes_code.insert(funcoes_code.end(), final_body_code.begin(), final_body_code.end());
          string func_body_label_name = use_label(func_body_label_def) + yyvsp[-7].c[0]; 
          
          yyval.c.clear();
          yyval.c.push_back(yyvsp[-7].c[0]);                 
          yyval.c.push_back("&");                 
          yyval.c.push_back(yyvsp[-7].c[0]);         
          yyval.c.push_back("{}");                     
          yyval.c.push_back("=");                         
          yyval.c.push_back("'&funcao'");             
          yyval.c.push_back(func_body_label_name);     
          yyval.c.push_back("[=]");                    
          yyval.c.push_back("^");                      
      }
#line 1739 "y.tab.c"
    break;

  case 20: /* expression_statement: E ';'  */
#line 308 "mini_js.y"
                             { 
             if(!yyvsp[-1].c.empty()) yyval.c = yyvsp[-1].c + "^"; 
         }
#line 1747 "y.tab.c"
    break;

  case 21: /* $@3: %empty  */
#line 314 "mini_js.y"
            { current_decl_kind = "let";   }
#line 1753 "y.tab.c"
    break;

  case 22: /* declaration_statement: LET $@3 var_list ';'  */
#line 314 "mini_js.y"
                                                          { yyval = yyvsp[-1]; }
#line 1759 "y.tab.c"
    break;

  case 23: /* $@4: %empty  */
#line 315 "mini_js.y"
            { current_decl_kind = "const"; }
#line 1765 "y.tab.c"
    break;

  case 24: /* declaration_statement: CONST $@4 var_list ';'  */
#line 315 "mini_js.y"
                                                          { yyval = yyvsp[-1]; }
#line 1771 "y.tab.c"
    break;

  case 25: /* $@5: %empty  */
#line 316 "mini_js.y"
            { current_decl_kind = "var";   }
#line 1777 "y.tab.c"
    break;

  case 26: /* declaration_statement: VAR $@5 var_list ';'  */
#line 316 "mini_js.y"
                                                          { yyval = yyvsp[-1]; }
#line 1783 "y.tab.c"
    break;

  case 27: /* for_init: LET var_list  */
#line 319 "mini_js.y"
                        { yyval = yyvsp[0]; }
#line 1789 "y.tab.c"
    break;

  case 28: /* for_init: E_optional  */
#line 320 "mini_js.y"
                      { yyval.c = yyvsp[0].c + "^"; }
#line 1795 "y.tab.c"
    break;

  case 30: /* E_optional: %empty  */
#line 323 "mini_js.y"
                        { yyval.c.clear(); }
#line 1801 "y.tab.c"
    break;

  case 31: /* param_list: %empty  */
#line 325 "mini_js.y"
                                    { yyval.params.clear(); yyval.c.clear(); }
#line 1807 "y.tab.c"
    break;

  case 32: /* param_list: param_list_nonempty  */
#line 326 "mini_js.y"
                                    { yyval = yyvsp[0]; }
#line 1813 "y.tab.c"
    break;

  case 33: /* param_list: param_list_nonempty ','  */
#line 327 "mini_js.y"
                                      { yyval = yyvsp[-1]; }
#line 1819 "y.tab.c"
    break;

  case 35: /* param_list_nonempty: param_list_nonempty ',' param_decl  */
#line 331 "mini_js.y"
                                                         {
                        yyval = yyvsp[-2];
                        yyval.params.insert(yyval.params.end(), yyvsp[0].params.begin(), yyvsp[0].params.end());
                        yyval.c.insert(yyval.c.end(), yyvsp[0].c.begin(), yyvsp[0].c.end());
                      }
#line 1829 "y.tab.c"
    break;

  case 36: /* param_decl: ID  */
#line 339 "mini_js.y"
                { 
               yyval.c.clear();
               yyval.params.push_back(yyvsp[0].c[0]);
               yyval.c.push_back("%%NO_DEFAULT%%");
               yyval.c.push_back("%%END_DEFAULT%%");
             }
#line 1840 "y.tab.c"
    break;

  case 37: /* param_decl: ID '=' E  */
#line 345 "mini_js.y"
                      {
               yyval.params.push_back(yyvsp[-2].c[0]);
               yyval.c = yyvsp[0].c; 
               yyval.c.push_back("%%END_DEFAULT%%");
             }
#line 1850 "y.tab.c"
    break;

  case 38: /* arg_list: %empty  */
#line 352 "mini_js.y"
                                  { yyval.c.clear(); yyval.params.clear(); }
#line 1856 "y.tab.c"
    break;

  case 39: /* arg_list: arg_list_nonempty  */
#line 353 "mini_js.y"
                                  { yyval = yyvsp[0]; }
#line 1862 "y.tab.c"
    break;

  case 40: /* arg_list: arg_list_nonempty ','  */
#line 354 "mini_js.y"
                                    { yyval = yyvsp[-1]; }
#line 1868 "y.tab.c"
    break;

  case 41: /* arg_list_nonempty: E  */
#line 357 "mini_js.y"
                                    {
                                        yyval.c = yyvsp[0].c; 
                                        yyval.params.push_back("arg"); 
                                      }
#line 1877 "y.tab.c"
    break;

  case 42: /* arg_list_nonempty: arg_list_nonempty ',' E  */
#line 361 "mini_js.y"
                                            {
                                        yyval = yyvsp[-2]; 
                                        yyval.c = yyval.c + yyvsp[0].c; 
                                        yyval.params.push_back("arg"); 
                                      }
#line 1887 "y.tab.c"
    break;

  case 43: /* var_list: var_decl ',' var_list  */
#line 369 "mini_js.y"
                                 { yyval.c = yyvsp[-2].c + yyvsp[0].c; }
#line 1893 "y.tab.c"
    break;

  case 45: /* var_decl: ID  */
#line 374 "mini_js.y"
         {
           string var_name = yyvsp[0].c[0];
           map<string, int>& currentScope = symbolTableStack.back();
           if (currentScope.count(var_name) == 0) {
               yyval.c = yyvsp[0].c + "&"; 
           } else {
               yyval.c.clear(); 
           }
           declare_var(var_name, yyvsp[0].linha);
         }
#line 1908 "y.tab.c"
    break;

  case 46: /* var_decl: ID '=' E  */
#line 385 "mini_js.y"
         {
           string var_name = yyvsp[-2].c[0];
           map<string, int>& currentScope = symbolTableStack.back();
           if (currentScope.count(var_name) == 0) {
               yyval.c = yyvsp[-2].c + "&" + yyvsp[-2].c + yyvsp[0].c + "=" + "^";
           } else {
               yyval.c = yyvsp[-2].c + yyvsp[0].c + "=" + "^";
           }
           declare_var(var_name, yyvsp[-2].linha);
         }
#line 1923 "y.tab.c"
    break;

  case 47: /* LVALUE: ID  */
#line 396 "mini_js.y"
            { 
           yyval.c = yyvsp[0].c; 
           yyval.esq.clear(); yyval.dir.clear(); 
         }
#line 1932 "y.tab.c"
    break;

  case 48: /* LVALUEPROP: LVALUE '[' E ']'  */
#line 401 "mini_js.y"
                                 { yyval.c.clear(); yyval.esq = yyvsp[-3].c + "@"; yyval.dir = yyvsp[-1].c; }
#line 1938 "y.tab.c"
    break;

  case 49: /* LVALUEPROP: LVALUE '.' ID  */
#line 402 "mini_js.y"
                                { yyval.c.clear(); yyval.esq = yyvsp[-2].c + "@"; yyval.dir = yyvsp[0].c; }
#line 1944 "y.tab.c"
    break;

  case 50: /* LVALUEPROP: LVALUEPROP '[' E ']'  */
#line 403 "mini_js.y"
                                  { yyval.c.clear(); yyval.esq = yyvsp[-3].esq + yyvsp[-3].dir + "[@]"; yyval.dir = yyvsp[-1].c; }
#line 1950 "y.tab.c"
    break;

  case 51: /* LVALUEPROP: LVALUEPROP '.' ID  */
#line 404 "mini_js.y"
                                  { yyval.c.clear(); yyval.esq = yyvsp[-2].esq + yyvsp[-2].dir + "[@]"; yyval.dir = yyvsp[0].c; }
#line 1956 "y.tab.c"
    break;

  case 52: /* LVALUEPROP: E '[' E ']'  */
#line 405 "mini_js.y"
                                { yyval.c.clear(); yyval.esq = yyvsp[-3].c; yyval.dir = yyvsp[-1].c; }
#line 1962 "y.tab.c"
    break;

  case 53: /* LVALUEPROP: E '.' ID  */
#line 406 "mini_js.y"
                                { yyval.c.clear(); yyval.esq = yyvsp[-2].c; yyval.dir = yyvsp[0].c; }
#line 1968 "y.tab.c"
    break;

  case 54: /* E: LVALUE '=' E  */
#line 409 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "="; }
#line 1974 "y.tab.c"
    break;

  case 55: /* E: LVALUEPROP '=' E  */
#line 410 "mini_js.y"
                         { yyval.c = yyvsp[-2].esq + yyvsp[-2].dir + yyvsp[0].c + "[=]"; }
#line 1980 "y.tab.c"
    break;

  case 56: /* E: LVALUE MAIS_IGUAL E  */
#line 412 "mini_js.y"
                           { yyval.c = yyvsp[-2].c + yyvsp[-2].c + "@" + yyvsp[0].c + "+" + "="; }
#line 1986 "y.tab.c"
    break;

  case 57: /* E: LVALUEPROP MAIS_IGUAL E  */
#line 413 "mini_js.y"
                            {
      string tB = gera_temp("esq"), tI = gera_temp("dir");
      yyval.c = vector<string>{"<{"} + 
             tB + "&" + tB + yyvsp[-2].esq + "=" + "^" + 
             tI + "&" + tI + yyvsp[-2].dir + "=" + "^" + 
             tB + "@" + tI + "@" + 
             tB + "@" + tI + "@" + "[@]" + yyvsp[0].c + "+" + 
             "[=]" + 
             "}>";
    }
#line 2001 "y.tab.c"
    break;

  case 58: /* E: MAIS_MAIS LVALUE  */
#line 424 "mini_js.y"
                                     { yyval.c = yyvsp[0].c + yyvsp[0].c + "@" + "1" + "+" + "="; }
#line 2007 "y.tab.c"
    break;

  case 59: /* E: MENOS_MENOS LVALUE  */
#line 425 "mini_js.y"
                                     { yyval.c = yyvsp[0].c + yyvsp[0].c + "@" + "1" + "-" + "="; }
#line 2013 "y.tab.c"
    break;

  case 60: /* E: MAIS_MAIS LVALUEPROP  */
#line 427 "mini_js.y"
    { string tB = gera_temp("esq"), tI = gera_temp("dir");
      yyval.c = vector<string>{"<{"} +
             tB + "&" + tB + yyvsp[0].esq + "=" + "^" + 
             tI + "&" + tI + yyvsp[0].dir + "=" + "^" + 
             tB + "@" + tI + "@" +                
             tB + "@" + tI + "@" + "[@]" + "1" + "+" + 
             "[=]" +                             
             "}>";
    }
#line 2027 "y.tab.c"
    break;

  case 61: /* E: MENOS_MENOS LVALUEPROP  */
#line 437 "mini_js.y"
    { string tB = gera_temp("esq"), tI = gera_temp("dir");
      yyval.c = vector<string>{"<{"} +
             tB + "&" + tB + yyvsp[0].esq + "=" + "^" + 
             tI + "&" + tI + yyvsp[0].dir + "=" + "^" + 
             tB + "@" + tI + "@" + 
             tB + "@" + tI + "@" + "[@]" + "1" + "-" +
             "[=]" + 
             "}>";
    }
#line 2041 "y.tab.c"
    break;

  case 62: /* E: LVALUE MAIS_MAIS  */
#line 448 "mini_js.y"
    { yyval.c = yyvsp[-1].c + "@" + yyvsp[-1].c + yyvsp[-1].c + "@" + "1" + "+" + "=" + "^"; }
#line 2047 "y.tab.c"
    break;

  case 63: /* E: LVALUE MENOS_MENOS  */
#line 450 "mini_js.y"
    { yyval.c = yyvsp[-1].c + "@" + yyvsp[-1].c + yyvsp[-1].c + "@" + "1" + "-" + "=" + "^"; }
#line 2053 "y.tab.c"
    break;

  case 64: /* E: LVALUEPROP MAIS_MAIS  */
#line 453 "mini_js.y"
    { string esq = gera_temp("esq"); string dir = gera_temp("dir");
      yyval.c = vector<string>{"<{"} 
           + esq + "&" + esq + yyvsp[-1].esq + "=" + "^"
           + dir + "&" + dir + yyvsp[-1].dir + "=" + "^"
           + esq + "@" + dir + "@" + "[@]"        
           + esq + "@" + dir + "@"             
           + esq + "@" + dir + "@" + "[@]"     
           + "1" + "+" + "[=]" + "^" + "}>";   
    }
#line 2067 "y.tab.c"
    break;

  case 65: /* E: LVALUEPROP MENOS_MENOS  */
#line 463 "mini_js.y"
    { string esq = gera_temp("esq"); string dir = gera_temp("dir");
      yyval.c = vector<string>{"<{"} 
           + esq + "&" + esq + yyvsp[-1].esq + "=" + "^"
           + dir + "&" + dir + yyvsp[-1].dir + "=" + "^"
           + esq + "@" + dir + "@" + "[@]"        
           + esq + "@" + dir + "@"             
           + esq + "@" + dir + "@" + "[@]"     
           + "1" + "-" + "[=]" + "^" + "}>";   
    }
#line 2081 "y.tab.c"
    break;

  case 66: /* E: E '+' E  */
#line 473 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "+"; }
#line 2087 "y.tab.c"
    break;

  case 67: /* E: E '-' E  */
#line 474 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "-"; }
#line 2093 "y.tab.c"
    break;

  case 68: /* E: E '*' E  */
#line 475 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "*"; }
#line 2099 "y.tab.c"
    break;

  case 69: /* E: E '/' E  */
#line 476 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "/"; }
#line 2105 "y.tab.c"
    break;

  case 70: /* E: E '%' E  */
#line 477 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "%"; }
#line 2111 "y.tab.c"
    break;

  case 71: /* E: E '<' E  */
#line 478 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "<"; }
#line 2117 "y.tab.c"
    break;

  case 72: /* E: E '>' E  */
#line 479 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + ">"; }
#line 2123 "y.tab.c"
    break;

  case 73: /* E: E IGUAL E  */
#line 480 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "=="; }
#line 2129 "y.tab.c"
    break;

  case 74: /* E: E ME_IG E  */
#line 481 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "<="; }
#line 2135 "y.tab.c"
    break;

  case 75: /* E: E MA_IG E  */
#line 482 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + ">="; }
#line 2141 "y.tab.c"
    break;

  case 76: /* E: E DIF E  */
#line 483 "mini_js.y"
                         { yyval.c = yyvsp[-2].c + yyvsp[0].c + "!="; }
#line 2147 "y.tab.c"
    break;

  case 77: /* E: CDOUBLE  */
#line 484 "mini_js.y"
                         { yyval.c = yyvsp[0].c; }
#line 2153 "y.tab.c"
    break;

  case 78: /* E: CINT  */
#line 485 "mini_js.y"
                         { yyval.c = yyvsp[0].c; }
#line 2159 "y.tab.c"
    break;

  case 79: /* E: CSTRING  */
#line 486 "mini_js.y"
                         { yyval.c = yyvsp[0].c; }
#line 2165 "y.tab.c"
    break;

  case 80: /* E: TRUE  */
#line 487 "mini_js.y"
                         { yyval.c = vector<string>{"true"}; }
#line 2171 "y.tab.c"
    break;

  case 81: /* E: FALSE  */
#line 488 "mini_js.y"
                         { yyval.c = vector<string>{"false"}; }
#line 2177 "y.tab.c"
    break;

  case 82: /* E: LVALUE  */
#line 489 "mini_js.y"
                         { yyval.c = yyvsp[0].c + "@"; }
#line 2183 "y.tab.c"
    break;

  case 83: /* E: LVALUEPROP  */
#line 490 "mini_js.y"
                         { yyval.c = yyvsp[0].esq + yyvsp[0].dir + "[@]"; }
#line 2189 "y.tab.c"
    break;

  case 84: /* E: '(' E ')'  */
#line 491 "mini_js.y"
                         { yyval.c = yyvsp[-1].c; }
#line 2195 "y.tab.c"
    break;

  case 85: /* E: '{' '}'  */
#line 492 "mini_js.y"
                         { yyval.c = vector<string>{"{}"}; }
#line 2201 "y.tab.c"
    break;

  case 86: /* E: '[' ']'  */
#line 493 "mini_js.y"
                         { yyval.c = vector<string>{"[]"}; }
#line 2207 "y.tab.c"
    break;

  case 87: /* E: '-' E  */
#line 494 "mini_js.y"
                         { yyval.c = vector<string>{"0"} + yyvsp[0].c + "-"; }
#line 2213 "y.tab.c"
    break;

  case 88: /* E: E '(' arg_list ')'  */
#line 496 "mini_js.y"
    {
      yyval.c = yyvsp[-1].c + to_string(yyvsp[-1].params.size()) + yyvsp[-3].c + "$"; 
    }
#line 2221 "y.tab.c"
    break;


#line 2225 "y.tab.c"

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

#line 501 "mini_js.y"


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
