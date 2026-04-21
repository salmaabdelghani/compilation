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

#ifndef YY_YY_SQL2_TAB_H_INCLUDED
# define YY_YY_SQL2_TAB_H_INCLUDED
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
    KEYWORD_SELECT = 258,          /* KEYWORD_SELECT  */
    KEYWORD_DISTINCT = 259,        /* KEYWORD_DISTINCT  */
    KEYWORD_ALL = 260,             /* KEYWORD_ALL  */
    KEYWORD_AS = 261,              /* KEYWORD_AS  */
    KEYWORD_FROM = 262,            /* KEYWORD_FROM  */
    KEYWORD_WHERE = 263,           /* KEYWORD_WHERE  */
    KEYWORD_GROUP = 264,           /* KEYWORD_GROUP  */
    KEYWORD_BY = 265,              /* KEYWORD_BY  */
    KEYWORD_HAVING = 266,          /* KEYWORD_HAVING  */
    KEYWORD_ORDER = 267,           /* KEYWORD_ORDER  */
    KEYWORD_LIMIT = 268,           /* KEYWORD_LIMIT  */
    KEYWORD_OFFSET = 269,          /* KEYWORD_OFFSET  */
    KEYWORD_AND = 270,             /* KEYWORD_AND  */
    KEYWORD_OR = 271,              /* KEYWORD_OR  */
    KEYWORD_NOT = 272,             /* KEYWORD_NOT  */
    KEYWORD_IN = 273,              /* KEYWORD_IN  */
    KEYWORD_IS = 274,              /* KEYWORD_IS  */
    KEYWORD_LIKE = 275,            /* KEYWORD_LIKE  */
    KEYWORD_BETWEEN = 276,         /* KEYWORD_BETWEEN  */
    KEYWORD_ASC = 277,             /* KEYWORD_ASC  */
    KEYWORD_DESC = 278,            /* KEYWORD_DESC  */
    KEYWORD_NULL = 279,            /* KEYWORD_NULL  */
    KEYWORD_DELETE = 280,          /* KEYWORD_DELETE  */
    KEYWORD_UPDATE = 281,          /* KEYWORD_UPDATE  */
    KEYWORD_SET = 282,             /* KEYWORD_SET  */
    FUNC_COUNT = 283,              /* FUNC_COUNT  */
    FUNC_SUM = 284,                /* FUNC_SUM  */
    FUNC_AVG = 285,                /* FUNC_AVG  */
    FUNC_MIN = 286,                /* FUNC_MIN  */
    FUNC_MAX = 287,                /* FUNC_MAX  */
    FUNC_UPPER = 288,              /* FUNC_UPPER  */
    FUNC_LOWER = 289,              /* FUNC_LOWER  */
    IDENTIFIER = 290,              /* IDENTIFIER  */
    ATTR_TABLE = 291,              /* ATTR_TABLE  */
    NUMBER = 292,                  /* NUMBER  */
    LITERAL_REEL = 293,            /* LITERAL_REEL  */
    STRING = 294,                  /* STRING  */
    DATE = 295,                    /* DATE  */
    BOOL = 296,                    /* BOOL  */
    STAR = 297,                    /* STAR  */
    PERCENT = 298,                 /* PERCENT  */
    SLASH = 299,                   /* SLASH  */
    COMMA = 300,                   /* COMMA  */
    SEMICOLON = 301,               /* SEMICOLON  */
    LPAREN = 302,                  /* LPAREN  */
    RPAREN = 303,                  /* RPAREN  */
    EQUAL = 304,                   /* EQUAL  */
    LT = 305,                      /* LT  */
    GT = 306,                      /* GT  */
    LTE = 307,                     /* LTE  */
    GTE = 308,                     /* GTE  */
    NEQ = 309,                     /* NEQ  */
    PLUS = 310,                    /* PLUS  */
    MINUS = 311,                   /* MINUS  */
    COMMENT = 312                  /* COMMENT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 32 "sql2.y"

    char *sval;

#line 125 "sql2.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_SQL2_TAB_H_INCLUDED  */
