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

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

int line_num = 1, col_num = 1;

struct NodeData {
  vector<string> code;
  int line_num = 0;
  int col_num = 0;
  int num_args = 0;
  vector<vector<string>> defaults;
  bool has_return = false;
  bool has_decls = false; 
  vector<string> lhs;
  vector<string> rhs;
  set<string> used_vars;
  set<string> decl_vars;
  bool is_arrow = false;
  vector<vector<string>> args;

  void clear() {
    code.clear();
    line_num = 0;
    col_num = 0;
    num_args = 0;
    defaults.clear();
    has_return = false;
    has_decls = false;
    lhs.clear();
    rhs.clear();
    used_vars.clear();
    decl_vars.clear();
    is_arrow = false;
    args.clear();
  }
};

#define YYSTYPE NodeData

extern "C" int yylex();
int yyparse();
void yyerror(const char *);

map<string, int> global_vars = { {"undefined", 0} }; 
vector< map<string, int> > scopes; 
string cur_decl_type = "var"; 
vector<string> func_list; 
int func_depth = 0; 

void validate_ret() { 
    if (func_depth == 0) {
        fprintf(stderr, "Erro: Não é permitido 'return' fora de funções.\n");
        printf(".\n");
        exit(0);
    }
}

void err_undecl(string n) { 
    printf("Erro: a variável '%s' não foi declarada.\n", n.c_str());
    exit(1);
}

void err_dup(string n, int l) { 
    printf("Erro: a variável '%s' já foi declarada na linha %d.\n", n.c_str(), l);
    exit(1);
}

void add_var(string n, int l, string t) { 
    if (global_vars.count(n) > 0) {
        if (t == "let" || t == "const") {
            err_dup(n, global_vars[n]);
        }
    }
    global_vars[n] = l;
}

void verify_decl(string n) { 
    if (global_vars.find(n) != global_vars.end()) return;
    for (int i = scopes.size() - 1; i >= 0; i--) {
        if (scopes[i].find(n) != scopes[i].end()) return;
    }
    err_undecl(n);
}

set<string> get_all_vars() { 
    set<string> all;
    for (auto& p : global_vars) all.insert(p.first);
    for (auto& s : scopes) {
        for (auto& p : s) all.insert(p.first);
    }
    return all;
}

bool check_capture(string v, set<string>& locals, vector<vector<string>>& args) { 
    for (const auto& a : args) {
        string vn;
        if (a.size() == 1) vn = a[0];
        else if (a.size() == 2 && a.back() == "@") vn = a[0];
        else if (!a.empty() && a.back() == "[=]") vn = a[0];
        if (vn == v) return false;
    }
    if (locals.find(v) != locals.end()) return false;
    if (scopes.empty()) {
        if (global_vars.find(v) != global_vars.end()) return false;
    } else {
        if (scopes[0].find(v) != scopes[0].end()) return false;
    }
    set<string> all = get_all_vars();
    if (all.find(v) == all.end()) return false;
    if (v == "undefined" || v == "arguments") return false;
    return true;
}

vector<string> join_vecs( vector<string> a, vector<string> b ) {
  a.insert( a.end(), b.begin(), b.end() );
  return a;
}
vector<string> operator+( vector<string> a, vector<string> b ) { return join_vecs( a, b ); }
vector<string> operator+( vector<string> a, string b ) { a.push_back( b ); return a; }
vector<string> operator+( string a, vector<string> b ) { return vector<string>{ a } + b; }
vector<string> operator+( vector<string> a, const char* b ) { a.push_back( b ); return a; }
vector<string> operator+( const char* a, vector<string> b ) {
  vector<string> v = {a};
  v.insert( v.end(), b.begin(), b.end() );
  return v;
}

vector<string> resolve_labels( vector<string> inp ) { 
  map<string,int> lbls;
  vector<string> out;
  for( int i = 0; i < inp.size(); i++ ) 
    if( inp[i][0] == ':' ) lbls[inp[i].substr(1)] = out.size();
    else out.push_back( inp[i] );
  
  for( int i = 0; i < out.size(); i++ ) 
    if( lbls.count( out[i] ) > 0 ) out[i] = to_string(lbls[out[i]]);
    
  return out;
}

string gen_lbl( string p ) { 
  static int n = 0;
  return p + "_" + to_string( ++n ) + ":";
}

string gen_tmp( string n ) { 
    static int t = 0;
    return string("tmp_") + n + to_string(++t);
}

void print_code( vector<string> c ) { 
  for( string s : c ) cout << s << " ";
  cout << endl;  
}


#line 235 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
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
    ID_TOKEN = 258,                /* ID_TOKEN  */
    KW_IF = 259,                   /* KW_IF  */
    KW_ELSE = 260,                 /* KW_ELSE  */
    KW_LET = 261,                  /* KW_LET  */
    KW_FOR = 262,                  /* KW_FOR  */
    KW_WHILE = 263,                /* KW_WHILE  */
    KW_FUNCTION = 264,             /* KW_FUNCTION  */
    KW_RETURN = 265,               /* KW_RETURN  */
    ASM_BLOCK = 266,               /* ASM_BLOCK  */
    KW_CONST = 267,                /* KW_CONST  */
    KW_VAR = 268,                  /* KW_VAR  */
    KW_TRUE = 269,                 /* KW_TRUE  */
    KW_FALSE = 270,                /* KW_FALSE  */
    NUM_DOUBLE = 271,              /* NUM_DOUBLE  */
    STR_LITERAL = 272,             /* STR_LITERAL  */
    NUM_INT = 273,                 /* NUM_INT  */
    OP_AND = 274,                  /* OP_AND  */
    OP_OR = 275,                   /* OP_OR  */
    LE_OP = 276,                   /* LE_OP  */
    GE_OP = 277,                   /* GE_OP  */
    NE_OP = 278,                   /* NE_OP  */
    EQ_OP = 279,                   /* EQ_OP  */
    ADD_ASSIGN = 280,              /* ADD_ASSIGN  */
    INC_OP = 281,                  /* INC_OP  */
    DEC_OP = 282,                  /* DEC_OP  */
    ARROW_OP = 283,                /* ARROW_OP  */
    LOWER_THAN_ASSIGN = 284,       /* LOWER_THAN_ASSIGN  */
    UMINUS = 285,                  /* UMINUS  */
    PRE_INC = 286,                 /* PRE_INC  */
    PRE_DEC = 287                  /* PRE_DEC  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define ID_TOKEN 258
#define KW_IF 259
#define KW_ELSE 260
#define KW_LET 261
#define KW_FOR 262
#define KW_WHILE 263
#define KW_FUNCTION 264
#define KW_RETURN 265
#define ASM_BLOCK 266
#define KW_CONST 267
#define KW_VAR 268
#define KW_TRUE 269
#define KW_FALSE 270
#define NUM_DOUBLE 271
#define STR_LITERAL 272
#define NUM_INT 273
#define OP_AND 274
#define OP_OR 275
#define LE_OP 276
#define GE_OP 277
#define NE_OP 278
#define EQ_OP 279
#define ADD_ASSIGN 280
#define INC_OP 281
#define DEC_OP 282
#define ARROW_OP 283
#define LOWER_THAN_ASSIGN 284
#define UMINUS 285
#define PRE_INC 286
#define PRE_DEC 287

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID_TOKEN = 3,                   /* ID_TOKEN  */
  YYSYMBOL_KW_IF = 4,                      /* KW_IF  */
  YYSYMBOL_KW_ELSE = 5,                    /* KW_ELSE  */
  YYSYMBOL_KW_LET = 6,                     /* KW_LET  */
  YYSYMBOL_KW_FOR = 7,                     /* KW_FOR  */
  YYSYMBOL_KW_WHILE = 8,                   /* KW_WHILE  */
  YYSYMBOL_KW_FUNCTION = 9,                /* KW_FUNCTION  */
  YYSYMBOL_KW_RETURN = 10,                 /* KW_RETURN  */
  YYSYMBOL_ASM_BLOCK = 11,                 /* ASM_BLOCK  */
  YYSYMBOL_KW_CONST = 12,                  /* KW_CONST  */
  YYSYMBOL_KW_VAR = 13,                    /* KW_VAR  */
  YYSYMBOL_KW_TRUE = 14,                   /* KW_TRUE  */
  YYSYMBOL_KW_FALSE = 15,                  /* KW_FALSE  */
  YYSYMBOL_NUM_DOUBLE = 16,                /* NUM_DOUBLE  */
  YYSYMBOL_STR_LITERAL = 17,               /* STR_LITERAL  */
  YYSYMBOL_NUM_INT = 18,                   /* NUM_INT  */
  YYSYMBOL_OP_AND = 19,                    /* OP_AND  */
  YYSYMBOL_OP_OR = 20,                     /* OP_OR  */
  YYSYMBOL_LE_OP = 21,                     /* LE_OP  */
  YYSYMBOL_GE_OP = 22,                     /* GE_OP  */
  YYSYMBOL_NE_OP = 23,                     /* NE_OP  */
  YYSYMBOL_EQ_OP = 24,                     /* EQ_OP  */
  YYSYMBOL_ADD_ASSIGN = 25,                /* ADD_ASSIGN  */
  YYSYMBOL_INC_OP = 26,                    /* INC_OP  */
  YYSYMBOL_DEC_OP = 27,                    /* DEC_OP  */
  YYSYMBOL_ARROW_OP = 28,                  /* ARROW_OP  */
  YYSYMBOL_LOWER_THAN_ASSIGN = 29,         /* LOWER_THAN_ASSIGN  */
  YYSYMBOL_30_ = 30,                       /* '='  */
  YYSYMBOL_31_ = 31,                       /* '?'  */
  YYSYMBOL_32_ = 32,                       /* ':'  */
  YYSYMBOL_33_ = 33,                       /* '<'  */
  YYSYMBOL_34_ = 34,                       /* '>'  */
  YYSYMBOL_35_ = 35,                       /* '+'  */
  YYSYMBOL_36_ = 36,                       /* '-'  */
  YYSYMBOL_37_ = 37,                       /* '*'  */
  YYSYMBOL_38_ = 38,                       /* '/'  */
  YYSYMBOL_39_ = 39,                       /* '%'  */
  YYSYMBOL_UMINUS = 40,                    /* UMINUS  */
  YYSYMBOL_PRE_INC = 41,                   /* PRE_INC  */
  YYSYMBOL_PRE_DEC = 42,                   /* PRE_DEC  */
  YYSYMBOL_43_ = 43,                       /* '['  */
  YYSYMBOL_44_ = 44,                       /* '.'  */
  YYSYMBOL_45_ = 45,                       /* '('  */
  YYSYMBOL_46_ = 46,                       /* ';'  */
  YYSYMBOL_47_ = 47,                       /* '{'  */
  YYSYMBOL_48_ = 48,                       /* '}'  */
  YYSYMBOL_49_ = 49,                       /* ')'  */
  YYSYMBOL_50_ = 50,                       /* ','  */
  YYSYMBOL_51_ = 51,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 52,                  /* $accept  */
  YYSYMBOL_Start = 53,                     /* Start  */
  YYSYMBOL_PushScope = 54,                 /* PushScope  */
  YYSYMBOL_DeclKeyword = 55,               /* DeclKeyword  */
  YYSYMBOL_Stmts = 56,                     /* Stmts  */
  YYSYMBOL_Stmt = 57,                      /* Stmt  */
  YYSYMBOL_58_1 = 58,                      /* $@1  */
  YYSYMBOL_OptParams = 59,                 /* OptParams  */
  YYSYMBOL_Parameters = 60,                /* Parameters  */
  YYSYMBOL_OptArguments = 61,              /* OptArguments  */
  YYSYMBOL_Arguments = 62,                 /* Arguments  */
  YYSYMBOL_ArgumentsComma = 63,            /* ArgumentsComma  */
  YYSYMBOL_ForStmt = 64,                   /* ForStmt  */
  YYSYMBOL_WhileStmt = 65,                 /* WhileStmt  */
  YYSYMBOL_FirstExpr = 66,                 /* FirstExpr  */
  YYSYMBOL_Variables = 67,                 /* Variables  */
  YYSYMBOL_VarDeclaration = 68,            /* VarDeclaration  */
  YYSYMBOL_IfStmt = 69,                    /* IfStmt  */
  YYSYMBOL_LeftValue = 70,                 /* LeftValue  */
  YYSYMBOL_71_2 = 71,                      /* @2  */
  YYSYMBOL_ObjectProperties = 72,          /* ObjectProperties  */
  YYSYMBOL_PropAccess = 73,                /* PropAccess  */
  YYSYMBOL_ObjectProperty = 74,            /* ObjectProperty  */
  YYSYMBOL_ArrayElements = 75,             /* ArrayElements  */
  YYSYMBOL_AnonFunction = 76,              /* AnonFunction  */
  YYSYMBOL_77_3 = 77,                      /* $@3  */
  YYSYMBOL_ArrowFunction = 78,             /* ArrowFunction  */
  YYSYMBOL_79_4 = 79,                      /* @4  */
  YYSYMBOL_80_5 = 80,                      /* @5  */
  YYSYMBOL_81_6 = 81,                      /* @6  */
  YYSYMBOL_82_7 = 82,                      /* $@7  */
  YYSYMBOL_83_8 = 83,                      /* $@8  */
  YYSYMBOL_84_9 = 84,                      /* $@9  */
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
#define YYFINAL  55
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1129

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  52
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  34
/* YYNRULES -- Number of rules.  */
#define YYNRULES  107
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  209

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
      45,    49,    37,    35,    50,    36,    44,    38,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    32,    46,
      33,    30,    34,    31,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    43,     2,    51,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    47,     2,    48,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    40,    41,    42
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   187,   187,   190,   197,   198,   199,   202,   216,   219,
     225,   226,   227,   228,   235,   245,   246,   281,   288,   287,
     357,   365,   374,   375,   376,   379,   385,   391,   397,   405,
     411,   417,   420,   429,   437,   446,   456,   472,   492,   493,
     496,   497,   500,   512,   528,   540,   556,   555,   568,   574,
     577,   585,   594,   599,   606,   613,   622,   621,   713,   719,
     718,   783,   782,   815,   814,   873,   872,   933,   932,   972,
     971,  1036,  1041,  1061,  1081,  1101,  1121,  1141,  1150,  1163,
    1169,  1175,  1181,  1187,  1193,  1199,  1205,  1211,  1217,  1223,
    1229,  1235,  1241,  1247,  1248,  1249,  1250,  1251,  1252,  1258,
    1265,  1272,  1274,  1279,  1285,  1292,  1297,  1298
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
  "\"end of file\"", "error", "\"invalid token\"", "ID_TOKEN", "KW_IF",
  "KW_ELSE", "KW_LET", "KW_FOR", "KW_WHILE", "KW_FUNCTION", "KW_RETURN",
  "ASM_BLOCK", "KW_CONST", "KW_VAR", "KW_TRUE", "KW_FALSE", "NUM_DOUBLE",
  "STR_LITERAL", "NUM_INT", "OP_AND", "OP_OR", "LE_OP", "GE_OP", "NE_OP",
  "EQ_OP", "ADD_ASSIGN", "INC_OP", "DEC_OP", "ARROW_OP",
  "LOWER_THAN_ASSIGN", "'='", "'?'", "':'", "'<'", "'>'", "'+'", "'-'",
  "'*'", "'/'", "'%'", "UMINUS", "PRE_INC", "PRE_DEC", "'['", "'.'", "'('",
  "';'", "'{'", "'}'", "')'", "','", "']'", "$accept", "Start",
  "PushScope", "DeclKeyword", "Stmts", "Stmt", "$@1", "OptParams",
  "Parameters", "OptArguments", "Arguments", "ArgumentsComma", "ForStmt",
  "WhileStmt", "FirstExpr", "Variables", "VarDeclaration", "IfStmt",
  "LeftValue", "@2", "ObjectProperties", "PropAccess", "ObjectProperty",
  "ArrayElements", "AnonFunction", "$@3", "ArrowFunction", "@4", "@5",
  "@6", "$@7", "$@8", "$@9", "Expression", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-71)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-54)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     583,   -71,   -40,   -71,   -26,   -19,    -1,   663,   -71,   -71,
     -71,   -71,   -71,   -71,   -71,   698,   698,   698,   175,   214,
     -71,   -21,    31,    32,   583,   -71,   -71,   -71,   -71,     6,
      12,   -71,   -71,   890,   -71,   698,   628,   698,     0,    40,
       2,   -71,   -71,   919,    54,    54,    54,   -71,   -37,  1006,
      20,   -25,   762,   -71,   261,   -71,    19,     4,     1,   -71,
     698,   698,     9,   698,   698,   698,   698,   698,   698,   698,
     -71,   -71,     5,   698,   698,   698,   698,   698,   698,   698,
     698,   698,    60,   698,   -71,   797,    32,    29,  1006,   828,
      40,    47,    30,    28,    -2,   -71,   -71,   698,   -71,    36,
      56,   698,   -71,   698,    53,   -71,   307,   -33,   -71,   698,
     -71,    32,  1006,  1006,   -71,  1084,   169,  1064,  1064,  1064,
    1064,  1006,   -71,   -71,   977,  1064,  1064,    -5,    -5,    54,
      54,    54,   727,   -71,    39,    41,  1006,   583,   -71,   698,
     583,    43,   698,   -71,    86,    53,  1006,   -71,   -71,    46,
    1006,  1006,   698,   -71,   -71,    92,  1006,   -71,   -71,   698,
     698,   -71,   -71,   698,    95,   948,   -71,   -71,  1006,    57,
      71,   -71,   698,   -71,   -71,   -30,  1006,   -71,   583,  1006,
    1035,  1006,   583,   698,    58,   583,   698,   583,  1006,   -71,
     698,   353,   -71,   859,   583,   399,  1006,   445,   583,  1006,
     -71,   583,   491,   -71,   -71,   537,   -71,   -71,   -71
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    46,     0,     4,     0,     0,     0,     0,     5,     6,
      96,    97,    93,    95,    94,     0,     0,     0,     0,     0,
      15,     3,     0,     0,     2,     8,    11,    12,    10,    98,
      99,   106,    58,     0,    47,     0,     0,     0,     0,    24,
       0,    21,     3,     0,    75,    76,   105,   101,     0,    55,
       0,     0,     0,    17,     0,     1,    42,     0,    41,     7,
       0,     0,   107,     0,     0,     0,     0,     0,     0,     0,
      73,    74,     3,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    31,    13,     0,     0,     0,    39,     0,
      24,    27,     0,    22,     0,   107,    20,     0,   102,     3,
       0,     0,   100,     0,    46,   103,     0,     0,    49,     0,
       9,     0,    71,    77,    14,    85,    86,    81,    82,    84,
      83,    72,     3,    59,     0,    79,    80,    87,    88,    89,
      90,    91,     0,    51,     0,    29,    33,     0,    38,     0,
       0,     0,     0,    56,    23,     0,    54,     3,    61,     3,
      34,    35,     0,    16,   104,     0,    43,    40,    65,     0,
       0,    50,    92,    30,    45,     0,    37,    18,    28,     0,
      25,    67,     0,     3,    63,   106,    52,    48,     0,    60,
      78,    32,     0,     0,     0,     0,     0,     0,    62,    69,
       0,     0,    44,     0,     0,     0,    26,     0,     0,    64,
      66,     0,     0,    57,    68,     0,    36,    19,    70
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -71,   -71,   -35,    67,   -51,   -20,   -71,    16,   -71,   -71,
     -71,   -71,   -71,   -71,   -71,   -70,   -71,   -71,   -71,   -71,
     -71,   -71,   -48,   -71,   -44,   -71,   -71,   -71,   -71,   -71,
     -71,   -71,   -71,    -7
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    22,    54,    23,    24,    25,   184,    92,    93,   134,
     135,    51,    26,    27,    87,    57,    58,    28,    29,    34,
     107,    30,   108,    48,    31,   169,    32,   159,   172,   190,
     178,   187,   198,    33
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      43,   145,    38,   106,    59,    35,    95,    94,    44,    45,
      46,    49,    52,    97,    98,   154,   138,   155,   -53,    36,
     -53,    70,    71,    72,   100,   101,    37,    53,    85,    88,
      89,    55,    78,    79,    80,    56,    60,   123,    81,    82,
      83,   157,    61,    91,    39,    90,   105,    39,    99,   109,
     110,   111,   122,   112,   113,   114,   115,   116,   117,   118,
     119,   120,   121,   133,   148,    95,   124,   125,   126,   127,
     128,   129,   130,   131,   132,   139,   136,   142,   144,   143,
      70,    71,    72,   147,   149,   152,    59,   158,   162,   170,
     146,   163,   167,   173,   150,   145,   151,    81,    82,    83,
     182,   186,   156,    86,   185,   194,   141,   177,   175,     0,
       0,     0,   171,     0,   174,     0,     0,   164,     0,     0,
     166,     0,     0,     0,     0,     0,     0,   191,     0,     0,
       0,     0,   165,     0,   195,   168,   197,     0,   189,     0,
       0,     0,     0,   202,     0,   176,     0,   205,     0,     0,
       0,     0,   179,   180,     0,     0,   181,     0,     0,     0,
       0,     0,   192,     0,     0,   188,     0,     0,     0,     0,
       0,    59,     0,     0,     0,    59,   193,    59,     1,   196,
      95,   206,    59,   199,    40,    59,     0,     0,     0,    10,
      11,    12,    13,    14,     0,    70,    71,    72,     0,     0,
       0,    15,    16,     0,    76,    77,    78,    79,    80,     0,
       0,    17,    81,    82,    83,     0,     0,     1,    18,     0,
      19,     0,    42,    40,     0,     0,    47,     0,    10,    11,
      12,    13,    14,     0,     0,     0,     0,     0,     0,     0,
      15,    16,     0,     0,     0,     0,     0,     0,     0,     0,
      17,     0,     0,     0,     0,     0,     0,    18,     0,    19,
       0,    42,     0,    50,   104,     2,     0,     3,     4,     5,
       6,     7,     0,     8,     9,    10,    11,    12,    13,    14,
       0,     0,     0,     0,     0,     0,     0,    15,    16,     0,
       0,     0,     0,     0,     0,     0,     0,    17,     0,     0,
       0,     0,     0,     0,    18,     0,    19,    20,    21,   105,
       1,     2,     0,     3,     4,     5,     6,     7,     0,     8,
       9,    10,    11,    12,    13,    14,     0,     0,     0,     0,
       0,     0,     0,    15,    16,     0,     0,     0,     0,     0,
       0,     0,     0,    17,     0,     0,     0,     0,     0,     0,
      18,     0,    19,    20,    21,   153,     1,     2,     0,     3,
       4,     5,     6,     7,     0,     8,     9,    10,    11,    12,
      13,    14,     0,     0,     0,     0,     0,     0,     0,    15,
      16,     0,     0,     0,     0,     0,     0,     0,     0,    17,
       0,     0,     0,     0,     0,     0,    18,     0,    19,    20,
      21,   200,     1,     2,     0,     3,     4,     5,     6,     7,
       0,     8,     9,    10,    11,    12,    13,    14,     0,     0,
       0,     0,     0,     0,     0,    15,    16,     0,     0,     0,
       0,     0,     0,     0,     0,    17,     0,     0,     0,     0,
       0,     0,    18,     0,    19,    20,    21,   203,     1,     2,
       0,     3,     4,     5,     6,     7,     0,     8,     9,    10,
      11,    12,    13,    14,     0,     0,     0,     0,     0,     0,
       0,    15,    16,     0,     0,     0,     0,     0,     0,     0,
       0,    17,     0,     0,     0,     0,     0,     0,    18,     0,
      19,    20,    21,   204,     1,     2,     0,     3,     4,     5,
       6,     7,     0,     8,     9,    10,    11,    12,    13,    14,
       0,     0,     0,     0,     0,     0,     0,    15,    16,     0,
       0,     0,     0,     0,     0,     0,     0,    17,     0,     0,
       0,     0,     0,     0,    18,     0,    19,    20,    21,   207,
       1,     2,     0,     3,     4,     5,     6,     7,     0,     8,
       9,    10,    11,    12,    13,    14,     0,     0,     0,     0,
       0,     0,     0,    15,    16,     0,     0,     0,     0,     0,
       0,     0,     0,    17,     0,     0,     0,     0,     0,     0,
      18,     0,    19,    20,    21,   208,     1,     2,     0,     3,
       4,     5,     6,     7,     0,     8,     9,    10,    11,    12,
      13,    14,     0,     0,     0,     0,     0,     0,     0,    15,
      16,     0,     0,     0,     0,     0,     0,     0,     0,    17,
       0,     0,     0,     0,     0,     0,    18,     0,    19,    20,
      21,     1,     0,     0,     3,     0,     0,    40,     0,     0,
       8,     9,    10,    11,    12,    13,    14,     0,     0,     0,
       0,     0,     0,     0,    15,    16,     0,     0,     0,     0,
       0,     0,     0,     0,    17,     0,     1,     0,     0,     0,
       0,    18,    40,    19,     0,    42,     0,    10,    11,    12,
      13,    14,     0,     0,     0,     0,     0,     0,     0,    15,
      16,     0,     0,     0,     0,     0,     0,     0,     0,    17,
       0,     1,     0,     0,     0,     0,    18,    40,    19,    41,
      42,     0,    10,    11,    12,    13,    14,     0,     0,     0,
       0,     0,     0,     0,    15,    16,     0,     0,     0,     0,
       0,     0,     0,     0,    17,     0,     0,     0,    95,     0,
       0,    18,     0,    19,     0,    42,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    72,     0,     0,    73,     0,
      74,    75,    76,    77,    78,    79,    80,     0,     0,     0,
      81,    82,    83,    95,     0,     0,     0,     0,   161,     0,
       0,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      72,     0,     0,    73,     0,    74,    75,    76,    77,    78,
      79,    80,     0,     0,     0,    81,    82,    83,    95,     0,
       0,   102,   103,     0,     0,     0,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    72,     0,     0,    73,     0,
      74,    75,    76,    77,    78,    79,    80,     0,     0,    95,
      81,    82,    83,     0,     0,     0,   137,    63,    64,    65,
      66,    67,    68,    69,    70,    71,    72,     0,     0,    73,
       0,    74,    75,    76,    77,    78,    79,    80,     0,     0,
      95,    81,    82,    83,     0,     0,     0,   140,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,     0,     0,
      73,     0,    74,    75,    76,    77,    78,    79,    80,     0,
       0,    62,    81,    82,    83,     0,     0,     0,   201,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,     0,
       0,    73,     0,    74,    75,    76,    77,    78,    79,    80,
      95,     0,     0,    81,    82,    83,    84,     0,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,     0,     0,
      73,     0,    74,    75,    76,    77,    78,    79,    80,    95,
       0,     0,    81,    82,    83,    96,     0,    63,    64,    65,
      66,    67,    68,    69,    70,    71,    72,     0,     0,    73,
       0,    74,    75,    76,    77,    78,    79,    80,    95,     0,
       0,    81,    82,    83,   183,     0,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    72,     0,     0,    73,   160,
      74,    75,    76,    77,    78,    79,    80,    95,     0,     0,
      81,    82,    83,     0,     0,    63,    64,    65,    66,    67,
      68,    69,    70,    71,    72,     0,     0,    73,     0,    74,
      75,    76,    77,    78,    79,    80,    95,     0,     0,    81,
      82,    83,     0,     0,    63,    64,    65,    66,    67,    68,
       0,    70,    71,    72,     0,     0,    73,     0,    74,    75,
      76,    77,    78,    79,    80,    95,     0,     0,    81,    82,
      83,     0,     0,    63,    64,   -54,   -54,   -54,   -54,     0,
      70,    71,    72,     0,     0,    95,     0,   -54,   -54,    76,
      77,    78,    79,    80,    64,     0,     0,    81,    82,    83,
      70,    71,    72,     0,     0,     0,     0,     0,     0,    76,
      77,    78,    79,    80,     0,     0,     0,    81,    82,    83
};

static const yytype_int16 yycheck[] =
{
       7,     3,     3,    54,    24,    45,    11,    42,    15,    16,
      17,    18,    19,    50,    51,    48,    86,    50,    48,    45,
      50,    26,    27,    28,    49,    50,    45,    48,    35,    36,
      37,     0,    37,    38,    39,     3,    30,    72,    43,    44,
      45,   111,    30,     3,    45,    45,    48,    45,    28,    30,
      46,    50,    47,    60,    61,    46,    63,    64,    65,    66,
      67,    68,    69,     3,    99,    11,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    46,    83,    30,    50,    49,
      26,    27,    28,    47,    28,    32,   106,   122,    49,     3,
      97,    50,    49,    47,   101,     3,   103,    43,    44,    45,
       5,    30,   109,    36,    47,    47,    90,   155,   152,    -1,
      -1,    -1,   147,    -1,   149,    -1,    -1,   137,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,   178,    -1,    -1,
      -1,    -1,   139,    -1,   185,   142,   187,    -1,   173,    -1,
      -1,    -1,    -1,   194,    -1,   152,    -1,   198,    -1,    -1,
      -1,    -1,   159,   160,    -1,    -1,   163,    -1,    -1,    -1,
      -1,    -1,   182,    -1,    -1,   172,    -1,    -1,    -1,    -1,
      -1,   191,    -1,    -1,    -1,   195,   183,   197,     3,   186,
      11,   201,   202,   190,     9,   205,    -1,    -1,    -1,    14,
      15,    16,    17,    18,    -1,    26,    27,    28,    -1,    -1,
      -1,    26,    27,    -1,    35,    36,    37,    38,    39,    -1,
      -1,    36,    43,    44,    45,    -1,    -1,     3,    43,    -1,
      45,    -1,    47,     9,    -1,    -1,    51,    -1,    14,    15,
      16,    17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      26,    27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    -1,    -1,    -1,    -1,    -1,    -1,    43,    -1,    45,
      -1,    47,    -1,    49,     3,     4,    -1,     6,     7,     8,
       9,    10,    -1,    12,    13,    14,    15,    16,    17,    18,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,    27,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    -1,    -1,
      -1,    -1,    -1,    -1,    43,    -1,    45,    46,    47,    48,
       3,     4,    -1,     6,     7,     8,     9,    10,    -1,    12,
      13,    14,    15,    16,    17,    18,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    26,    27,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    -1,    -1,    -1,    -1,    -1,    -1,
      43,    -1,    45,    46,    47,    48,     3,     4,    -1,     6,
       7,     8,     9,    10,    -1,    12,    13,    14,    15,    16,
      17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      -1,    -1,    -1,    -1,    -1,    -1,    43,    -1,    45,    46,
      47,    48,     3,     4,    -1,     6,     7,     8,     9,    10,
      -1,    12,    13,    14,    15,    16,    17,    18,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    26,    27,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    36,    -1,    -1,    -1,    -1,
      -1,    -1,    43,    -1,    45,    46,    47,    48,     3,     4,
      -1,     6,     7,     8,     9,    10,    -1,    12,    13,    14,
      15,    16,    17,    18,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    26,    27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    -1,    -1,    -1,    -1,    -1,    -1,    43,    -1,
      45,    46,    47,    48,     3,     4,    -1,     6,     7,     8,
       9,    10,    -1,    12,    13,    14,    15,    16,    17,    18,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,    27,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    -1,    -1,
      -1,    -1,    -1,    -1,    43,    -1,    45,    46,    47,    48,
       3,     4,    -1,     6,     7,     8,     9,    10,    -1,    12,
      13,    14,    15,    16,    17,    18,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    26,    27,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    -1,    -1,    -1,    -1,    -1,    -1,
      43,    -1,    45,    46,    47,    48,     3,     4,    -1,     6,
       7,     8,     9,    10,    -1,    12,    13,    14,    15,    16,
      17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      -1,    -1,    -1,    -1,    -1,    -1,    43,    -1,    45,    46,
      47,     3,    -1,    -1,     6,    -1,    -1,     9,    -1,    -1,
      12,    13,    14,    15,    16,    17,    18,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    26,    27,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    36,    -1,     3,    -1,    -1,    -1,
      -1,    43,     9,    45,    -1,    47,    -1,    14,    15,    16,
      17,    18,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      -1,     3,    -1,    -1,    -1,    -1,    43,     9,    45,    46,
      47,    -1,    14,    15,    16,    17,    18,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    26,    27,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    36,    -1,    -1,    -1,    11,    -1,
      -1,    43,    -1,    45,    -1,    47,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    -1,    -1,    31,    -1,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      43,    44,    45,    11,    -1,    -1,    -1,    -1,    51,    -1,
      -1,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    -1,    -1,    31,    -1,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    43,    44,    45,    11,    -1,
      -1,    49,    50,    -1,    -1,    -1,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    -1,    -1,    31,    -1,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    11,
      43,    44,    45,    -1,    -1,    -1,    49,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    -1,    -1,    31,
      -1,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      11,    43,    44,    45,    -1,    -1,    -1,    49,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    -1,    -1,
      31,    -1,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    11,    43,    44,    45,    -1,    -1,    -1,    49,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    -1,
      -1,    31,    -1,    33,    34,    35,    36,    37,    38,    39,
      11,    -1,    -1,    43,    44,    45,    46,    -1,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    -1,    -1,
      31,    -1,    33,    34,    35,    36,    37,    38,    39,    11,
      -1,    -1,    43,    44,    45,    46,    -1,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    -1,    -1,    31,
      -1,    33,    34,    35,    36,    37,    38,    39,    11,    -1,
      -1,    43,    44,    45,    46,    -1,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    -1,    -1,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    11,    -1,    -1,
      43,    44,    45,    -1,    -1,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    -1,    -1,    31,    -1,    33,
      34,    35,    36,    37,    38,    39,    11,    -1,    -1,    43,
      44,    45,    -1,    -1,    19,    20,    21,    22,    23,    24,
      -1,    26,    27,    28,    -1,    -1,    31,    -1,    33,    34,
      35,    36,    37,    38,    39,    11,    -1,    -1,    43,    44,
      45,    -1,    -1,    19,    20,    21,    22,    23,    24,    -1,
      26,    27,    28,    -1,    -1,    11,    -1,    33,    34,    35,
      36,    37,    38,    39,    20,    -1,    -1,    43,    44,    45,
      26,    27,    28,    -1,    -1,    -1,    -1,    -1,    -1,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    43,    44,    45
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     6,     7,     8,     9,    10,    12,    13,
      14,    15,    16,    17,    18,    26,    27,    36,    43,    45,
      46,    47,    53,    55,    56,    57,    64,    65,    69,    70,
      73,    76,    78,    85,    71,    45,    45,    45,     3,    45,
       9,    46,    47,    85,    85,    85,    85,    51,    75,    85,
      49,    63,    85,    48,    54,     0,     3,    67,    68,    57,
      30,    30,    11,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    31,    33,    34,    35,    36,    37,    38,
      39,    43,    44,    45,    46,    85,    55,    66,    85,    85,
      45,     3,    59,    60,    54,    11,    46,    50,    51,    28,
      49,    50,    49,    50,     3,    48,    56,    72,    74,    30,
      46,    50,    85,    85,    46,    85,    85,    85,    85,    85,
      85,    85,    47,    54,    85,    85,    85,    85,    85,    85,
      85,    85,    85,     3,    61,    62,    85,    49,    67,    46,
      49,    59,    30,    49,    50,     3,    85,    47,    54,    28,
      85,    85,    32,    48,    48,    50,    85,    67,    54,    79,
      32,    51,    49,    50,    57,    85,    57,    49,    85,    77,
       3,    54,    80,    47,    54,    76,    85,    74,    82,    85,
      85,    85,     5,    46,    58,    47,    30,    83,    85,    54,
      81,    56,    57,    85,    47,    56,    85,    56,    84,    85,
      48,    49,    56,    48,    48,    56,    57,    48,    48
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    52,    53,    54,    55,    55,    55,    56,    56,    57,
      57,    57,    57,    57,    57,    57,    57,    57,    58,    57,
      57,    57,    59,    59,    59,    60,    60,    60,    60,    61,
      61,    61,    62,    62,    63,    63,    64,    65,    66,    66,
      67,    67,    68,    68,    69,    69,    71,    70,    72,    72,
      73,    73,    74,    74,    75,    75,    77,    76,    76,    79,
      78,    80,    78,    81,    78,    82,    78,    83,    78,    84,
      78,    85,    85,    85,    85,    85,    85,    85,    85,    85,
      85,    85,    85,    85,    85,    85,    85,    85,    85,    85,
      85,    85,    85,    85,    85,    85,    85,    85,    85,    85,
      85,    85,    85,    85,    85,    85,    85,    85
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     1,     1,     1,     2,     1,     3,
       1,     1,     1,     2,     3,     1,     4,     2,     0,     9,
       3,     2,     1,     2,     0,     3,     5,     1,     3,     1,
       2,     0,     3,     1,     3,     3,     9,     5,     2,     1,
       3,     1,     1,     3,     7,     5,     0,     2,     3,     1,
       4,     3,     3,     3,     3,     1,     0,     8,     1,     0,
       5,     0,     6,     0,     7,     0,     7,     0,     8,     0,
       9,     3,     3,     2,     2,     2,     2,     3,     5,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     4,     1,     1,     1,     1,     1,     1,     1,
       3,     2,     3,     3,     4,     2,     1,     2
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
  case 2: /* Start: Stmts  */
#line 187 "mini_js.y"
              { print_code( resolve_labels( yyvsp[0].code + "." + func_list ) ); }
#line 1732 "y.tab.c"
    break;

  case 3: /* PushScope: %empty  */
#line 190 "mini_js.y"
            { 
               scopes.push_back(global_vars);
               global_vars.clear();
               global_vars["undefined"] = 0;
             }
#line 1742 "y.tab.c"
    break;

  case 4: /* DeclKeyword: KW_LET  */
#line 197 "mini_js.y"
                        { cur_decl_type = "let"; }
#line 1748 "y.tab.c"
    break;

  case 5: /* DeclKeyword: KW_CONST  */
#line 198 "mini_js.y"
                    { cur_decl_type = "const"; }
#line 1754 "y.tab.c"
    break;

  case 6: /* DeclKeyword: KW_VAR  */
#line 199 "mini_js.y"
                    { cur_decl_type = "var"; }
#line 1760 "y.tab.c"
    break;

  case 7: /* Stmts: Stmts Stmt  */
#line 203 "mini_js.y"
     { 
       if (yyvsp[-1].has_return) {
         yyval = yyvsp[-1];
       } else {
         yyval.code = yyvsp[-1].code + yyvsp[0].code;
         yyval.has_return = yyvsp[0].has_return;
         yyval.has_decls = yyvsp[-1].has_decls || yyvsp[0].has_decls;
       }
       yyval.used_vars.insert(yyvsp[-1].used_vars.begin(), yyvsp[-1].used_vars.end());
       yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
       yyval.decl_vars.insert(yyvsp[-1].decl_vars.begin(), yyvsp[-1].decl_vars.end());
       yyval.decl_vars.insert(yyvsp[0].decl_vars.begin(), yyvsp[0].decl_vars.end());
     }
#line 1778 "y.tab.c"
    break;

  case 8: /* Stmts: Stmt  */
#line 216 "mini_js.y"
            { yyval = yyvsp[0]; }
#line 1784 "y.tab.c"
    break;

  case 9: /* Stmt: DeclKeyword Variables ';'  */
#line 220 "mini_js.y"
    { 
      yyval.code = yyvsp[-1].code; 
      yyval.has_return = false; 
      yyval.has_decls = true;
    }
#line 1794 "y.tab.c"
    break;

  case 10: /* Stmt: IfStmt  */
#line 225 "mini_js.y"
             { yyval = yyvsp[0]; }
#line 1800 "y.tab.c"
    break;

  case 11: /* Stmt: ForStmt  */
#line 226 "mini_js.y"
              { yyval = yyvsp[0]; yyval.has_return = false; }
#line 1806 "y.tab.c"
    break;

  case 12: /* Stmt: WhileStmt  */
#line 227 "mini_js.y"
                { yyval = yyvsp[0]; yyval.has_return = false; }
#line 1812 "y.tab.c"
    break;

  case 13: /* Stmt: Expression ';'  */
#line 229 "mini_js.y"
      {
         yyval.code = yyvsp[-1].code + "^";
         yyval.has_return = false;
         yyval.has_decls = false;
         yyval.used_vars = yyvsp[-1].used_vars;
      }
#line 1823 "y.tab.c"
    break;

  case 14: /* Stmt: Expression ASM_BLOCK ';'  */
#line 236 "mini_js.y"
      { 
        yyval.code = yyvsp[-2].code + yyvsp[-1].code; 
        if (!yyvsp[-1].code.empty() && yyvsp[-1].code.back() == "undefined") {
             yyval.code.push_back("^");
        }
        yyval.has_return = false; 
        yyval.has_decls = false; 
      }
#line 1836 "y.tab.c"
    break;

  case 15: /* Stmt: ';'  */
#line 245 "mini_js.y"
          { yyval.code.clear(); yyval.has_return = false; yyval.has_decls = false; }
#line 1842 "y.tab.c"
    break;

  case 16: /* Stmt: '{' PushScope Stmts '}'  */
#line 247 "mini_js.y"
      { 
        if (yyvsp[-1].has_return && yyvsp[-1].has_decls) {
            vector<string> cd = yyvsp[-1].code;
            int last_ret = -1;
            for (int i = cd.size() - 3; i >= 0; i--) {
                if (i + 2 < cd.size() && 
                    cd[i] == "'&retorno'" && 
                    cd[i+1] == "@" && 
                    cd[i+2] == "~") {
                    last_ret = i;
                    break;
                }
            }
            
            if (last_ret >= 0) {
                cd.insert(cd.begin() + last_ret, "}>");
                cd.insert(cd.begin(), "<{");
                yyval.code = cd;
            } else {
                yyval.code = "<{" + cd + "}>";
            }
        } else if (yyvsp[-1].has_return && !yyvsp[-1].has_decls) {
            yyval.code = yyvsp[-1].code;
        } else {
            yyval.code = "<{" + yyvsp[-1].code + "}>";
        }
        
        yyval.has_return = yyvsp[-1].has_return;
        yyval.has_decls = false;
        yyval.used_vars = yyvsp[-1].used_vars;
        yyval.decl_vars = yyvsp[-1].decl_vars;
        global_vars = scopes.back();
        scopes.pop_back();
      }
#line 1881 "y.tab.c"
    break;

  case 17: /* Stmt: '{' '}'  */
#line 282 "mini_js.y"
      { 
        yyval.code.clear();
        yyval.has_return = false;
        yyval.has_decls = false;
      }
#line 1891 "y.tab.c"
    break;

  case 18: /* $@1: %empty  */
#line 288 "mini_js.y"
    { 
      string fn = yyvsp[-3].code[0];
      add_var(fn, yyvsp[-3].line_num, "let"); 
      scopes.push_back(global_vars); 
      global_vars = map<string, int>(); 
      global_vars["undefined"] = 0;       
      func_depth++;
      
      for (size_t _i = 0; _i < yyvsp[-1].code.size(); ++_i) {
          add_var(yyvsp[-1].code[_i], line_num, "let"); 
      }
    }
#line 1908 "y.tab.c"
    break;

  case 19: /* Stmt: KW_FUNCTION ID_TOKEN '(' OptParams ')' $@1 '{' Stmts '}'  */
#line 301 "mini_js.y"
    {
        string fn = yyvsp[-7].code[0];
        string flbl = gen_lbl(fn);
        string dflbl = ":" + flbl;

        yyval.code = vector<string>{fn} + "&" +
               fn + "{}" + "=" + 
               "'&funcao'" + 
               flbl + 
               "[=]" + 
               "^";
        yyval.has_return = false;
        yyval.has_decls = false;

        vector<string> pcode;
        for(int i = 0; i < yyvsp[-5].code.size(); i++) {
            string pn = yyvsp[-5].code[i];
            
            pcode = pcode +
                         pn + "&" +
                         pn + "arguments" + "@" +
                         to_string(i) + "[@]" + "=" + "^";
            
            if (i < yyvsp[-5].defaults.size() && !yyvsp[-5].defaults[i].empty()) {
                string ldef = gen_lbl("fim_default");
                string dldef = ":" + ldef;
                
                pcode = pcode +
                             pn + "@" + 
                             "undefined" + "@" + 
                             "==" + 
                             "!" + 
                             ldef + "?" +
                             pn + 
                             yyvsp[-5].defaults[i] + 
                             "=" + "^" +
                             dldef;
            }
        }

        vector<string> bcode = yyvsp[-1].code;
        vector<string> dret;
        if (!yyvsp[-1].has_return) {
            dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
        }

        func_list = func_list +
            dflbl +
            pcode +
            bcode +
            dret;

        global_vars = scopes.back();
        scopes.pop_back();
        func_depth--;
    }
#line 1969 "y.tab.c"
    break;

  case 20: /* Stmt: KW_RETURN Expression ';'  */
#line 358 "mini_js.y"
      { 
        validate_ret();
        yyval.code = yyvsp[-1].code + "'&retorno'" + "@" + "~"; 
        yyval.has_return = true;
        yyval.has_decls = false;
        yyval.used_vars = yyvsp[-1].used_vars;
      }
#line 1981 "y.tab.c"
    break;

  case 21: /* Stmt: KW_RETURN ';'  */
#line 366 "mini_js.y"
      { 
        validate_ret();
        yyval.code = vector<string>{"undefined"} + "@" + "'&retorno'" + "@" + "~"; 
        yyval.has_return = true;
        yyval.has_decls = false;
      }
#line 1992 "y.tab.c"
    break;

  case 22: /* OptParams: Parameters  */
#line 374 "mini_js.y"
                       { yyval = yyvsp[0]; }
#line 1998 "y.tab.c"
    break;

  case 23: /* OptParams: Parameters ','  */
#line 375 "mini_js.y"
                        { yyval = yyvsp[-1]; }
#line 2004 "y.tab.c"
    break;

  case 24: /* OptParams: %empty  */
#line 376 "mini_js.y"
         { yyval.code.clear(); }
#line 2010 "y.tab.c"
    break;

  case 25: /* Parameters: Parameters ',' ID_TOKEN  */
#line 380 "mini_js.y"
      { 
        yyval.code = yyvsp[-2].code + yyvsp[0].code; 
        yyval.defaults = yyvsp[-2].defaults;
        yyval.defaults.push_back(vector<string>{}); 
      }
#line 2020 "y.tab.c"
    break;

  case 26: /* Parameters: Parameters ',' ID_TOKEN '=' Expression  */
#line 386 "mini_js.y"
      { 
        yyval.code = yyvsp[-4].code + yyvsp[-2].code; 
        yyval.defaults = yyvsp[-4].defaults;
        yyval.defaults.push_back(yyvsp[0].code); 
      }
#line 2030 "y.tab.c"
    break;

  case 27: /* Parameters: ID_TOKEN  */
#line 392 "mini_js.y"
      { 
        yyval = yyvsp[0]; 
        yyval.defaults.clear();
        yyval.defaults.push_back(vector<string>{}); 
      }
#line 2040 "y.tab.c"
    break;

  case 28: /* Parameters: ID_TOKEN '=' Expression  */
#line 398 "mini_js.y"
      { 
        yyval = yyvsp[-2]; 
        yyval.defaults.clear();
        yyval.defaults.push_back(yyvsp[0].code); 
      }
#line 2050 "y.tab.c"
    break;

  case 29: /* OptArguments: Arguments  */
#line 406 "mini_js.y"
       { 
         yyval.code = yyvsp[0].code + to_string(yyvsp[0].num_args); 
         yyval.num_args = yyvsp[0].num_args; 
         yyval.args = yyvsp[0].args;
       }
#line 2060 "y.tab.c"
    break;

  case 30: /* OptArguments: Arguments ','  */
#line 412 "mini_js.y"
       { 
         yyval.code = yyvsp[-1].code + to_string(yyvsp[-1].num_args); 
         yyval.num_args = yyvsp[-1].num_args; 
         yyval.args = yyvsp[-1].args;
       }
#line 2070 "y.tab.c"
    break;

  case 31: /* OptArguments: %empty  */
#line 417 "mini_js.y"
       { yyval.code = vector<string>{"0"}; yyval.num_args = 0; }
#line 2076 "y.tab.c"
    break;

  case 32: /* Arguments: Arguments ',' Expression  */
#line 421 "mini_js.y"
      { 
        yyval.code = yyvsp[-2].code + yyvsp[0].code; 
        yyval.num_args = yyvsp[-2].num_args + 1; 
        yyval.used_vars = yyvsp[-2].used_vars;
        yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
        yyval.args = yyvsp[-2].args;
        yyval.args.push_back(yyvsp[0].code);
      }
#line 2089 "y.tab.c"
    break;

  case 33: /* Arguments: Expression  */
#line 430 "mini_js.y"
      { 
        yyval = yyvsp[0]; 
        yyval.num_args = 1; 
        yyval.args = vector<vector<string>>{yyvsp[0].code};
      }
#line 2099 "y.tab.c"
    break;

  case 34: /* ArgumentsComma: ArgumentsComma ',' Expression  */
#line 438 "mini_js.y"
        {
          yyval.code = yyvsp[-2].code + yyvsp[0].code;
          yyval.num_args = yyvsp[-2].num_args + 1;
          yyval.used_vars = yyvsp[-2].used_vars;
          yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
          yyval.args = yyvsp[-2].args;
          yyval.args.push_back(yyvsp[0].code);
        }
#line 2112 "y.tab.c"
    break;

  case 35: /* ArgumentsComma: Expression ',' Expression  */
#line 447 "mini_js.y"
        {
          yyval.code = yyvsp[-2].code + yyvsp[0].code;
          yyval.num_args = 2;
          yyval.used_vars = yyvsp[-2].used_vars;
          yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
          yyval.args = vector<vector<string>>{yyvsp[-2].code, yyvsp[0].code};
        }
#line 2124 "y.tab.c"
    break;

  case 36: /* ForStmt: KW_FOR '(' FirstExpr ';' Expression ';' Expression ')' Stmt  */
#line 457 "mini_js.y"
    { string lend = gen_lbl( "fim_for" );
      string lcond = gen_lbl( "condicao_for" );
      string lcmd = gen_lbl( "comando_for" );
      string dlend = ":" + lend;
      string dlcond = ":" + lcond;
      string dlcmd = ":" + lcmd;
      
      yyval.code = yyvsp[-6].code + dlcond +
             yyvsp[-4].code + lcmd + "?" + lend + "#" +
             dlcmd + yyvsp[0].code + 
             yyvsp[-2].code + "^" + lcond + "#" +
             dlend;
    }
#line 2142 "y.tab.c"
    break;

  case 37: /* WhileStmt: KW_WHILE '(' Expression ')' Stmt  */
#line 473 "mini_js.y"
      {
        string lcond = gen_lbl( "while_cond" );
        string lbody = gen_lbl( "while_body" );
        string lend = gen_lbl( "while_fim" );
        string dlcond = ":" + lcond;
        string dlbody = ":" + lbody;
        string dlend = ":" + lend;

        yyval.code = dlcond +   
               yyvsp[-2].code +             
               lbody + "?" +   
               lend + "#" +    
               dlbody +     
               yyvsp[0].code +             
               lcond + "#" + 
               dlend;       
      }
#line 2164 "y.tab.c"
    break;

  case 38: /* FirstExpr: DeclKeyword Variables  */
#line 492 "mini_js.y"
                                  { yyval.code = yyvsp[0].code; }
#line 2170 "y.tab.c"
    break;

  case 39: /* FirstExpr: Expression  */
#line 493 "mini_js.y"
                    { yyval.code = yyvsp[0].code + "^"; }
#line 2176 "y.tab.c"
    break;

  case 40: /* Variables: VarDeclaration ',' Variables  */
#line 496 "mini_js.y"
                                         { yyval.code = yyvsp[-2].code + yyvsp[0].code; }
#line 2182 "y.tab.c"
    break;

  case 42: /* VarDeclaration: ID_TOKEN  */
#line 501 "mini_js.y"
     { 
       string vn = yyvsp[0].code[0];
       
       if (global_vars.count(vn) == 0) {
           yyval.code = yyvsp[0].code + "&";
       } else {
           yyval.code.clear();
       }
       add_var(vn, yyvsp[0].line_num, cur_decl_type);
       yyval.decl_vars.insert(vn);
     }
#line 2198 "y.tab.c"
    break;

  case 43: /* VarDeclaration: ID_TOKEN '=' Expression  */
#line 513 "mini_js.y"
     { 
       string vn = yyvsp[-2].code[0];
       vector<string> ce = yyvsp[0].code;

       if (global_vars.count(vn) == 0) {
           yyval.code = yyvsp[-2].code + "&" + yyvsp[-2].code + ce + "=" + "^";
       } else {
           yyval.code = yyvsp[-2].code + ce + "=" + "^";
       }
       add_var(vn, yyvsp[-2].line_num, cur_decl_type);
       yyval.decl_vars.insert(vn);
       yyval.used_vars = yyvsp[0].used_vars;
     }
#line 2216 "y.tab.c"
    break;

  case 44: /* IfStmt: KW_IF '(' Expression ')' Stmt KW_ELSE Stmt  */
#line 529 "mini_js.y"
    { string ltrue = gen_lbl( "lbl_true" );
        string lend = gen_lbl( "lbl_fim_if" );
        string dltrue = ":" + ltrue;
        string dlend = ":" + lend;
    
        yyval.code = yyvsp[-4].code + 
               ltrue + "?" + 
               yyvsp[0].code + lend + "#" + 
               dltrue + yyvsp[-2].code + 
               dlend;
         }
#line 2232 "y.tab.c"
    break;

  case 45: /* IfStmt: KW_IF '(' Expression ')' Stmt  */
#line 541 "mini_js.y"
         {
           string ltrue = gen_lbl( "lbl_true" );
           string lend = gen_lbl( "lbl_fim_if" );
           string dltrue = ":" + ltrue;
           string dlend = ":" + lend;
           
           yyval.code = yyvsp[-2].code +             
                  ltrue + "?" +    
                  lend + "#" +  
                  dltrue + 
                  yyvsp[0].code +              
                  dlend;
         }
#line 2250 "y.tab.c"
    break;

  case 46: /* @2: %empty  */
#line 556 "mini_js.y"
       { 
         yyval.code = yyvsp[0].code; 
         yyval.lhs = yyvsp[0].code; 
       }
#line 2259 "y.tab.c"
    break;

  case 47: /* LeftValue: ID_TOKEN @2  */
#line 560 "mini_js.y"
       { 
         yyval.code = yyvsp[-1].code; 
         yyval.lhs.clear(); 
         yyval.rhs.clear();
         yyval.used_vars.insert(yyvsp[-1].code[0]);
       }
#line 2270 "y.tab.c"
    break;

  case 48: /* ObjectProperties: ObjectProperties ',' ObjectProperty  */
#line 569 "mini_js.y"
          {
            yyval.code = yyvsp[-2].code + yyvsp[0].code;
            yyval.used_vars = yyvsp[-2].used_vars;
            yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
          }
#line 2280 "y.tab.c"
    break;

  case 49: /* ObjectProperties: ObjectProperty  */
#line 574 "mini_js.y"
                           { yyval = yyvsp[0]; }
#line 2286 "y.tab.c"
    break;

  case 50: /* PropAccess: Expression '[' Expression ']'  */
#line 578 "mini_js.y"
           { 
             yyval.code.clear();
             yyval.lhs = yyvsp[-3].code;
             yyval.rhs = yyvsp[-1].code;
             yyval.used_vars = yyvsp[-3].used_vars;
             yyval.used_vars.insert(yyvsp[-1].used_vars.begin(), yyvsp[-1].used_vars.end());
           }
#line 2298 "y.tab.c"
    break;

  case 51: /* PropAccess: Expression '.' ID_TOKEN  */
#line 586 "mini_js.y"
           { 
             yyval.code.clear();
             yyval.lhs = yyvsp[-2].code;
             yyval.rhs = vector<string>{"'" + yyvsp[0].code[0] + "'"};
             yyval.used_vars = yyvsp[-2].used_vars;
           }
#line 2309 "y.tab.c"
    break;

  case 52: /* ObjectProperty: ID_TOKEN ':' Expression  */
#line 595 "mini_js.y"
         {
           yyval.code = vector<string>{"'" + yyvsp[-2].code[0] + "'"} + yyvsp[0].code + "[<=]";
           yyval.used_vars = yyvsp[0].used_vars;
         }
#line 2318 "y.tab.c"
    break;

  case 53: /* ObjectProperty: ID_TOKEN ':' AnonFunction  */
#line 600 "mini_js.y"
         {
           yyval.code = vector<string>{"'" + yyvsp[-2].code[0] + "'"} + yyvsp[0].code + "[<=]";
           yyval.used_vars = yyvsp[0].used_vars;
         }
#line 2327 "y.tab.c"
    break;

  case 54: /* ArrayElements: ArrayElements ',' Expression  */
#line 607 "mini_js.y"
            {
              yyval.code = yyvsp[-2].code + to_string(yyvsp[-2].num_args) + yyvsp[0].code + "[<=]";
              yyval.num_args = yyvsp[-2].num_args + 1;
              yyval.used_vars = yyvsp[-2].used_vars;
              yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
            }
#line 2338 "y.tab.c"
    break;

  case 55: /* ArrayElements: Expression  */
#line 614 "mini_js.y"
            {
              yyval.code = vector<string>{"0"} + yyvsp[0].code + "[<=]";
              yyval.num_args = 1;
              yyval.used_vars = yyvsp[0].used_vars;
            }
#line 2348 "y.tab.c"
    break;

  case 56: /* $@3: %empty  */
#line 622 "mini_js.y"
                {
                  scopes.push_back(global_vars); 
                  global_vars = map<string, int>(); 
                  global_vars["undefined"] = 0;
                  func_depth++;  
                  
                  for (size_t _i = 0; _i < yyvsp[-1].code.size(); ++_i) {
                      add_var(yyvsp[-1].code[_i], line_num, "let"); 
                  }
                }
#line 2363 "y.tab.c"
    break;

  case 57: /* AnonFunction: KW_FUNCTION '(' OptParams ')' $@3 '{' Stmts '}'  */
#line 633 "mini_js.y"
                {
                  string flbl = gen_lbl("anon");
                  string dflbl = ":" + flbl;
                  
                  set<string> outer = get_all_vars();
                  set<string> caps;
                  
                  for (auto& var : yyvsp[-1].used_vars) {
                      if (yyvsp[-1].decl_vars.find(var) == yyvsp[-1].decl_vars.end() &&
                          find(yyvsp[-5].code.begin(), yyvsp[-5].code.end(), var) == yyvsp[-5].code.end() &&
                          outer.find(var) != outer.end() &&
                          var != "undefined" && var != "arguments") {
                          caps.insert(var);
                      }
                  }
                  
                  vector<string> cap_code;
                  if (!caps.empty()) {
                      cap_code.push_back("'captura'");
                      cap_code.push_back("{}");
                      for (auto& var : caps) {
                          cap_code.push_back("'" + var + "'");
                          cap_code.push_back(var);
                          cap_code.push_back("@");
                          cap_code.push_back("[<=]");
                      }
                      cap_code.push_back("[<=]");
                  }
                  
                  yyval.code = vector<string>{"{}"} + 
                         "'&funcao'" + flbl + "[<=]";
                  
                  if (!caps.empty()) {
                      yyval.code = yyval.code + cap_code;
                  }
                  
                  yyval.used_vars = caps;
                  
                  vector<string> pcode;
                  for(int i = 0; i < yyvsp[-5].code.size(); i++) {
                      string pn = yyvsp[-5].code[i];
                      
                      pcode = pcode +
                                   pn + "&" +
                                   pn + "arguments" + "@" +
                                   to_string(i) + "[@]" + "=" + "^";
                      
                      if (i < yyvsp[-5].defaults.size() && !yyvsp[-5].defaults[i].empty()) {
                          string ldef = gen_lbl("fim_default");
                          string dldef = ":" + ldef;
                          
                          pcode = pcode +
                                       pn + "@" + 
                                       "undefined" + "@" + 
                                       "==" + 
                                       "!" + 
                                       ldef + "?" +
                                       pn + 
                                       yyvsp[-5].defaults[i] + 
                                       "=" + "^" +
                                       dldef;
                      }
                  }

                  vector<string> bcode = yyvsp[-1].code;
                  vector<string> dret;
                  if (!yyvsp[-1].has_return) {
                      dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                  }

                  func_list = func_list +
                      dflbl +
                      pcode +
                      bcode +
                      dret;

                  global_vars = scopes.back();
                  scopes.pop_back();
                  func_depth--;
                }
#line 2448 "y.tab.c"
    break;

  case 58: /* AnonFunction: ArrowFunction  */
#line 713 "mini_js.y"
                              { yyval = yyvsp[0]; }
#line 2454 "y.tab.c"
    break;

  case 59: /* @4: %empty  */
#line 719 "mini_js.y"
               {
                 yyval.args = vector<vector<string>>{yyvsp[-2].code};
                 for (const auto& ac : yyval.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     
                     if (!isalpha(vn[0]) && vn[0] != '_') {
                         printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str());
                         exit(1);
                     }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
#line 2477 "y.tab.c"
    break;

  case 60: /* ArrowFunction: Expression ARROW_OP PushScope @4 Expression  */
#line 738 "mini_js.y"
               {
                 yyval.args = yyvsp[-1].args;
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : yyvsp[0].used_vars) {
                     if (check_capture(var, yyvsp[0].decl_vars, yyval.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 yyval.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) yyval.code = yyval.code + cap_code;
                 yyval.used_vars = caps;
                 
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : yyval.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = yyvsp[0].code + "'&retorno'" + "@" + "~";
                 func_list = func_list + dflbl + pcode + bcode;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
#line 2526 "y.tab.c"
    break;

  case 61: /* @5: %empty  */
#line 783 "mini_js.y"
               { yyval.args.clear(); func_depth++; }
#line 2532 "y.tab.c"
    break;

  case 62: /* ArrowFunction: '(' ')' ARROW_OP PushScope @5 Expression  */
#line 785 "mini_js.y"
               {
                 yyval.args.clear();
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : yyvsp[0].used_vars) {
                     if (check_capture(var, yyvsp[0].decl_vars, yyval.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 yyval.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) yyval.code = yyval.code + cap_code;
                 yyval.used_vars = caps;
                 vector<string> bcode = yyvsp[0].code + "'&retorno'" + "@" + "~";
                 func_list = func_list + dflbl + bcode;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
#line 2566 "y.tab.c"
    break;

  case 63: /* @6: %empty  */
#line 815 "mini_js.y"
               {
                 yyval.args = yyvsp[-3].args;
                 for (const auto& ac : yyval.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     if (!isalpha(vn[0]) && vn[0] != '_') { printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str()); exit(1); }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
#line 2585 "y.tab.c"
    break;

  case 64: /* ArrowFunction: '(' ArgumentsComma ')' ARROW_OP PushScope @6 Expression  */
#line 830 "mini_js.y"
               {
                 yyval.args = yyvsp[-1].args;
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : yyvsp[0].used_vars) {
                     if (check_capture(var, yyvsp[0].decl_vars, yyval.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 yyval.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) yyval.code = yyval.code + cap_code;
                 yyval.used_vars = caps;
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : yyval.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = yyvsp[0].code + "'&retorno'" + "@" + "~";
                 func_list = func_list + dflbl + pcode + bcode;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
#line 2632 "y.tab.c"
    break;

  case 65: /* $@7: %empty  */
#line 873 "mini_js.y"
               {
                 vector<vector<string>> args = vector<vector<string>>{yyvsp[-3].code};
                 for (const auto& ac : args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     if (!isalpha(vn[0]) && vn[0] != '_') { printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str()); exit(1); }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
#line 2651 "y.tab.c"
    break;

  case 66: /* ArrowFunction: Expression ARROW_OP '{' PushScope $@7 Stmts '}'  */
#line 888 "mini_js.y"
               {
                 yyval.args = vector<vector<string>>{yyvsp[-6].code};
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : yyvsp[-1].used_vars) {
                     if (check_capture(var, yyvsp[-1].decl_vars, yyval.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 yyval.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) yyval.code = yyval.code + cap_code;
                 yyval.used_vars = caps;
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : yyval.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = yyvsp[-1].code;
                 vector<string> dret;
                 if (!yyvsp[-1].has_return) dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                 func_list = func_list + dflbl + pcode + bcode + dret;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
#line 2700 "y.tab.c"
    break;

  case 67: /* $@8: %empty  */
#line 933 "mini_js.y"
               {
                 scopes.push_back(global_vars); 
                 global_vars = map<string, int>(); 
                 global_vars["undefined"] = 0;
                 func_depth++;
               }
#line 2711 "y.tab.c"
    break;

  case 68: /* ArrowFunction: '(' ')' ARROW_OP '{' PushScope $@8 Stmts '}'  */
#line 940 "mini_js.y"
               {
                 yyval.args.clear();
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : yyvsp[-1].used_vars) {
                     if (check_capture(var, yyvsp[-1].decl_vars, yyval.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 yyval.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) yyval.code = yyval.code + cap_code;
                 yyval.used_vars = caps;
                 vector<string> bcode = yyvsp[-1].code;
                 vector<string> dret;
                 if (!yyvsp[-1].has_return) dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                 func_list = func_list + dflbl + bcode + dret;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
#line 2747 "y.tab.c"
    break;

  case 69: /* $@9: %empty  */
#line 972 "mini_js.y"
               {
                 scopes.push_back(global_vars); 
                 global_vars = map<string, int>(); 
                 global_vars["undefined"] = 0;
                 vector<vector<string>> args = yyvsp[-4].args;
                 for (const auto& ac : args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     if (!isalpha(vn[0]) && vn[0] != '_') { printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str()); exit(1); }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
#line 2769 "y.tab.c"
    break;

  case 70: /* ArrowFunction: '(' ArgumentsComma ')' ARROW_OP '{' PushScope $@9 Stmts '}'  */
#line 990 "mini_js.y"
               {
                 yyval.args = yyvsp[-7].args;
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : yyvsp[-1].used_vars) {
                     if (check_capture(var, yyvsp[-1].decl_vars, yyval.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 yyval.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) yyval.code = yyval.code + cap_code;
                 yyval.used_vars = caps;
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : yyval.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = yyvsp[-1].code;
                 vector<string> dret;
                 if (!yyvsp[-1].has_return) dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                 func_list = func_list + dflbl + pcode + bcode + dret;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
#line 2818 "y.tab.c"
    break;

  case 71: /* Expression: LeftValue '=' Expression  */
#line 1037 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + "=";
      yyval.used_vars = yyvsp[0].used_vars;
    }
#line 2827 "y.tab.c"
    break;

  case 72: /* Expression: Expression ADD_ASSIGN Expression  */
#line 1042 "mini_js.y"
    { 
      if (!yyvsp[-2].rhs.empty()) { 
          string tB = gen_tmp("lhs"), tI = gen_tmp("rhs");
          yyval.code = vector<string>{"<{"} + 
                 tB + "&" + tB + yyvsp[-2].lhs + "=" + "^" + 
                 tI + "&" + tI + yyvsp[-2].rhs + "=" + "^" + 
                 tB + "@" + tI + "@" + 
                 tB + "@" + tI + "@" + "[@]" + yyvsp[0].code + "+" + 
                 "[=]" + "}>";
          yyval.used_vars = yyvsp[-2].used_vars;
          yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
      } else if (!yyvsp[-2].lhs.empty()) { 
          yyval.code = yyvsp[-2].lhs + yyvsp[-2].lhs + "@" + yyvsp[0].code + "+" + "=";
          yyval.used_vars = yyvsp[-2].used_vars;
          yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
      } else {
          yyerror("Invalid lvalue in +=");
      }
    }
#line 2851 "y.tab.c"
    break;

  case 73: /* Expression: Expression INC_OP  */
#line 1062 "mini_js.y"
    {
      if (!yyvsp[-1].rhs.empty()) { 
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          yyval.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + yyvsp[-1].lhs + "=" + "^" +
                 rhs + "&" + rhs + yyvsp[-1].rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "+" + "[=]" + "^" + "}>";
          yyval.used_vars = yyvsp[-1].used_vars;
      } else if (!yyvsp[-1].lhs.empty()) {
          yyval.code = yyvsp[-1].lhs + "@" + yyvsp[-1].lhs + yyvsp[-1].lhs + "@" + "1" + "+" + "=" + "^";
          yyval.used_vars = yyvsp[-1].used_vars;
      } else {
          yyerror("Invalid lvalue in ++");
      }
    }
#line 2875 "y.tab.c"
    break;

  case 74: /* Expression: Expression DEC_OP  */
#line 1082 "mini_js.y"
    { 
      if (!yyvsp[-1].rhs.empty()) {
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          yyval.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + yyvsp[-1].lhs + "=" + "^" +
                 rhs + "&" + rhs + yyvsp[-1].rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "-" + "[=]" + "^" + "}>";
          yyval.used_vars = yyvsp[-1].used_vars;
      } else if (!yyvsp[-1].lhs.empty()) { 
          yyval.code = yyvsp[-1].lhs + "@" + yyvsp[-1].lhs + yyvsp[-1].lhs + "@" + "1" + "-" + "=" + "^" ;
          yyval.used_vars = yyvsp[-1].used_vars;
      } else {
          yyerror("Invalid lvalue in --");
      }
    }
#line 2899 "y.tab.c"
    break;

  case 75: /* Expression: INC_OP Expression  */
#line 1102 "mini_js.y"
    { 
      if (!yyvsp[0].rhs.empty()) { 
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          yyval.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + yyvsp[0].lhs + "=" + "^" +
                 rhs + "&" + rhs + yyvsp[0].rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "+" +
                 "[=]" + "}>";
          yyval.used_vars = yyvsp[0].used_vars;
      } else if (!yyvsp[0].lhs.empty()) { 
          yyval.code = yyvsp[0].lhs + yyvsp[0].lhs + "@" + "1" + "+" + "=";
          yyval.used_vars = yyvsp[0].used_vars;
      } else {
          yyerror("Invalid lvalue in ++ (prefix)");
      }
    }
#line 2923 "y.tab.c"
    break;

  case 76: /* Expression: DEC_OP Expression  */
#line 1122 "mini_js.y"
    { 
      if (!yyvsp[0].rhs.empty()) { 
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          yyval.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + yyvsp[0].lhs + "=" + "^" +
                 rhs + "&" + rhs + yyvsp[0].rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "-" +
                 "[=]" + "}>";
          yyval.used_vars = yyvsp[0].used_vars;
      } else if (!yyvsp[0].lhs.empty()) { 
          yyval.code = yyvsp[0].lhs + yyvsp[0].lhs + "@" + "1" + "-" + "=";
          yyval.used_vars = yyvsp[0].used_vars;
      } else {
          yyerror("Invalid lvalue in -- (prefix)");
      }
    }
#line 2947 "y.tab.c"
    break;

  case 77: /* Expression: PropAccess '=' Expression  */
#line 1142 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].lhs + yyvsp[-2].rhs + yyvsp[0].code + "[=]";
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
      yyval.lhs = yyvsp[-2].lhs;
      yyval.rhs = yyvsp[-2].rhs;
    }
#line 2959 "y.tab.c"
    break;

  case 78: /* Expression: Expression '?' Expression ':' Expression  */
#line 1151 "mini_js.y"
    {
      string lfalse = gen_lbl("ternary_false");
      string lend = gen_lbl("ternary_end");
      string dlfalse = ":" + lfalse;
      string dlend = ":" + lend;
      
      yyval.code = yyvsp[-4].code + lfalse + "?" + yyvsp[0].code + lend + "#" + 
             dlfalse + yyvsp[-2].code + dlend;
      yyval.used_vars = yyvsp[-4].used_vars;
      yyval.used_vars.insert(yyvsp[-2].used_vars.begin(), yyvsp[-2].used_vars.end());
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 2976 "y.tab.c"
    break;

  case 79: /* Expression: Expression '<' Expression  */
#line 1164 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 2986 "y.tab.c"
    break;

  case 80: /* Expression: Expression '>' Expression  */
#line 1170 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 2996 "y.tab.c"
    break;

  case 81: /* Expression: Expression LE_OP Expression  */
#line 1176 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3006 "y.tab.c"
    break;

  case 82: /* Expression: Expression GE_OP Expression  */
#line 1182 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3016 "y.tab.c"
    break;

  case 83: /* Expression: Expression EQ_OP Expression  */
#line 1188 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3026 "y.tab.c"
    break;

  case 84: /* Expression: Expression NE_OP Expression  */
#line 1194 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3036 "y.tab.c"
    break;

  case 85: /* Expression: Expression OP_AND Expression  */
#line 1200 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3046 "y.tab.c"
    break;

  case 86: /* Expression: Expression OP_OR Expression  */
#line 1206 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3056 "y.tab.c"
    break;

  case 87: /* Expression: Expression '+' Expression  */
#line 1212 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3066 "y.tab.c"
    break;

  case 88: /* Expression: Expression '-' Expression  */
#line 1218 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3076 "y.tab.c"
    break;

  case 89: /* Expression: Expression '*' Expression  */
#line 1224 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3086 "y.tab.c"
    break;

  case 90: /* Expression: Expression '/' Expression  */
#line 1230 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3096 "y.tab.c"
    break;

  case 91: /* Expression: Expression '%' Expression  */
#line 1236 "mini_js.y"
    { 
      yyval.code = yyvsp[-2].code + yyvsp[0].code + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-2].used_vars;
      yyval.used_vars.insert(yyvsp[0].used_vars.begin(), yyvsp[0].used_vars.end());
    }
#line 3106 "y.tab.c"
    break;

  case 92: /* Expression: Expression '(' OptArguments ')'  */
#line 1242 "mini_js.y"
    { 
        yyval.code = yyvsp[-1].code + yyvsp[-3].code + "$";
        yyval.used_vars = yyvsp[-3].used_vars;
        yyval.used_vars.insert(yyvsp[-1].used_vars.begin(), yyvsp[-1].used_vars.end());
    }
#line 3116 "y.tab.c"
    break;

  case 93: /* Expression: NUM_DOUBLE  */
#line 1247 "mini_js.y"
               { yyval = yyvsp[0]; }
#line 3122 "y.tab.c"
    break;

  case 94: /* Expression: NUM_INT  */
#line 1248 "mini_js.y"
            { yyval = yyvsp[0]; }
#line 3128 "y.tab.c"
    break;

  case 95: /* Expression: STR_LITERAL  */
#line 1249 "mini_js.y"
                { yyval = yyvsp[0]; }
#line 3134 "y.tab.c"
    break;

  case 96: /* Expression: KW_TRUE  */
#line 1250 "mini_js.y"
            { yyval = yyvsp[0]; }
#line 3140 "y.tab.c"
    break;

  case 97: /* Expression: KW_FALSE  */
#line 1251 "mini_js.y"
             { yyval = yyvsp[0]; }
#line 3146 "y.tab.c"
    break;

  case 98: /* Expression: LeftValue  */
#line 1253 "mini_js.y"
    { 
      yyval.code = yyvsp[0].code + "@"; 
      yyval.used_vars.insert( yyvsp[0].code[0] );
      yyval.lhs = yyvsp[0].code; 
    }
#line 3156 "y.tab.c"
    break;

  case 99: /* Expression: PropAccess  */
#line 1259 "mini_js.y"
    {
      yyval.code = yyvsp[0].lhs + yyvsp[0].rhs + "[@]";
      yyval.used_vars = yyvsp[0].used_vars;
      yyval.lhs = yyvsp[0].lhs; 
      yyval.rhs = yyvsp[0].rhs;
    }
#line 3167 "y.tab.c"
    break;

  case 100: /* Expression: '(' Expression ')'  */
#line 1266 "mini_js.y"
    { 
      yyval.code = yyvsp[-1].code;
      yyval.used_vars = yyvsp[-1].used_vars;
      yyval.lhs = yyvsp[-1].lhs; 
      yyval.rhs = yyvsp[-1].rhs;
    }
#line 3178 "y.tab.c"
    break;

  case 101: /* Expression: '[' ']'  */
#line 1273 "mini_js.y"
    { yyval.code = vector<string>{"[]"}; }
#line 3184 "y.tab.c"
    break;

  case 102: /* Expression: '[' ArrayElements ']'  */
#line 1275 "mini_js.y"
    { 
      yyval.code = vector<string>{"[]"} + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-1].used_vars;
    }
#line 3193 "y.tab.c"
    break;

  case 103: /* Expression: '{' PushScope '}'  */
#line 1280 "mini_js.y"
    { 
      yyval.code = vector<string>{"{}"}; 
      global_vars = scopes.back();
      scopes.pop_back(); 
    }
#line 3203 "y.tab.c"
    break;

  case 104: /* Expression: '{' PushScope ObjectProperties '}'  */
#line 1286 "mini_js.y"
    { 
      yyval.code = vector<string>{"{}"} + yyvsp[-1].code;
      yyval.used_vars = yyvsp[-1].used_vars;
      global_vars = scopes.back();
      scopes.pop_back(); 
    }
#line 3214 "y.tab.c"
    break;

  case 105: /* Expression: '-' Expression  */
#line 1293 "mini_js.y"
    { 
      yyval.code = vector<string>{"0"} + yyvsp[0].code + "-";
      yyval.used_vars = yyvsp[0].used_vars;
    }
#line 3223 "y.tab.c"
    break;

  case 106: /* Expression: AnonFunction  */
#line 1297 "mini_js.y"
                 { yyval = yyvsp[0]; }
#line 3229 "y.tab.c"
    break;

  case 107: /* Expression: Expression ASM_BLOCK  */
#line 1299 "mini_js.y"
    {
      yyval.code = yyvsp[-1].code + yyvsp[0].code;
      yyval.used_vars = yyvsp[-1].used_vars;
    }
#line 3238 "y.tab.c"
    break;


#line 3242 "y.tab.c"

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

#line 1305 "mini_js.y"


#include "lex.yy.c"

void yyerror( const char* st ) {
  printf( "Erro de sintaxe: %s próximo a '%s' (linha %d, coluna %d)\n", st, yytext, line_num, col_num );
  exit(1);
}

int main( int argc, char* argv[] ) {
  yyparse();
  return 0;
}
