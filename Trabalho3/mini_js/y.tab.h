/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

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
    ID = 258,                      /* ID  */
    CSTRING = 259,                 /* CSTRING  */
    CINT = 260,                    /* CINT  */
    CDOUBLE = 261,                 /* CDOUBLE  */
    CBOOL = 262,                   /* CBOOL  */
    IF = 263,                      /* IF  */
    ELSE = 264,                    /* ELSE  */
    LET = 265,                     /* LET  */
    CONST = 266,                   /* CONST  */
    VAR = 267,                     /* VAR  */
    PRINT = 268,                   /* PRINT  */
    FOR = 269,                     /* FOR  */
    AND = 270,                     /* AND  */
    OR = 271,                      /* OR  */
    ME_IG = 272,                   /* ME_IG  */
    MA_IG = 273,                   /* MA_IG  */
    DIF = 274,                     /* DIF  */
    IGUAL = 275,                   /* IGUAL  */
    NEW_OBJECT = 276,              /* NEW_OBJECT  */
    NEW_ARRAY = 277,               /* NEW_ARRAY  */
    UNARY = 278                    /* UNARY  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define ID 258
#define CSTRING 259
#define CINT 260
#define CDOUBLE 261
#define CBOOL 262
#define IF 263
#define ELSE 264
#define LET 265
#define CONST 266
#define VAR 267
#define PRINT 268
#define FOR 269
#define AND 270
#define OR 271
#define ME_IG 272
#define MA_IG 273
#define DIF 274
#define IGUAL 275
#define NEW_OBJECT 276
#define NEW_ARRAY 277
#define UNARY 278

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 70 "mini_js.y"

    Atributos* atr;
    char* str;

#line 118 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
