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

#ifndef YY_YY_BUILD_PARSER_TAB_H_INCLUDED
# define YY_YY_BUILD_PARSER_TAB_H_INCLUDED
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
    KW_IF = 258,                   /* KW_IF  */
    KW_ELSE = 259,                 /* KW_ELSE  */
    KW_WHILE = 260,                /* KW_WHILE  */
    KW_FOR = 261,                  /* KW_FOR  */
    KW_BREAK = 262,                /* KW_BREAK  */
    KW_CONTINUE = 263,             /* KW_CONTINUE  */
    KW_FUN = 264,                  /* KW_FUN  */
    KW_RETURN = 265,               /* KW_RETURN  */
    KW_LET = 266,                  /* KW_LET  */
    KW_TYPE = 267,                 /* KW_TYPE  */
    KW_TRUE = 268,                 /* KW_TRUE  */
    KW_FALSE = 269,                /* KW_FALSE  */
    KW_NEW = 270,                  /* KW_NEW  */
    KW_AND = 271,                  /* KW_AND  */
    KW_OR = 272,                   /* KW_OR  */
    KW_TRY = 273,                  /* KW_TRY  */
    KW_EXCEPT = 274,               /* KW_EXCEPT  */
    KW_INT = 275,                  /* KW_INT  */
    KW_FLOAT = 276,                /* KW_FLOAT  */
    KW_BOOL = 277,                 /* KW_BOOL  */
    KW_STRING = 278,               /* KW_STRING  */
    KW_DICT = 279,                 /* KW_DICT  */
    INT_LITERAL = 280,             /* INT_LITERAL  */
    FLOAT_LITERAL = 281,           /* FLOAT_LITERAL  */
    STRING_LITERAL = 282,          /* STRING_LITERAL  */
    IDENTIFIER = 283,              /* IDENTIFIER  */
    OP_PLUS = 284,                 /* OP_PLUS  */
    OP_MINUS = 285,                /* OP_MINUS  */
    OP_MUL = 286,                  /* OP_MUL  */
    OP_DIV = 287,                  /* OP_DIV  */
    OP_MOD = 288,                  /* OP_MOD  */
    OP_POW = 289,                  /* OP_POW  */
    OP_LT = 290,                   /* OP_LT  */
    OP_GT = 291,                   /* OP_GT  */
    OP_LE = 292,                   /* OP_LE  */
    OP_GE = 293,                   /* OP_GE  */
    OP_EQ = 294,                   /* OP_EQ  */
    OP_NE = 295,                   /* OP_NE  */
    OP_ASSIGN = 296,               /* OP_ASSIGN  */
    OP_CONCAT = 297,               /* OP_CONCAT  */
    LPAREN = 298,                  /* LPAREN  */
    RPAREN = 299,                  /* RPAREN  */
    LBRACE = 300,                  /* LBRACE  */
    RBRACE = 301,                  /* RBRACE  */
    LBRACKET = 302,                /* LBRACKET  */
    RBRACKET = 303,                /* RBRACKET  */
    SEMICOLON = 304,               /* SEMICOLON  */
    COMMA = 305,                   /* COMMA  */
    COLON = 306,                   /* COLON  */
    UMINUS = 307                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 58 "src/parser.y"

    int      ival;
    double   fval;
    char     *sval;
    ASTNode  *node;

#line 123 "build/parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_BUILD_PARSER_TAB_H_INCLUDED  */
