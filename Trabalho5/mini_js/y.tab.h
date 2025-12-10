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
