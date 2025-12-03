/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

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

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     WHEN = 258,
     IF = 259,
     THEN = 260,
     AND = 261,
     OR = 262,
     FOR = 263,
     DO = 264,
     END = 265,
     TURN_ON = 266,
     TURN_OFF = 267,
     TOGGLE = 268,
     ACTIVATE = 269,
     SECONDS = 270,
     MINUTES = 271,
     HOURS = 272,
     GT = 273,
     LT = 274,
     EQ = 275,
     ASSIGN = 276,
     IDENTIFIER = 277,
     NUMBER = 278
   };
#endif
/* Tokens.  */
#define WHEN 258
#define IF 259
#define THEN 260
#define AND 261
#define OR 262
#define FOR 263
#define DO 264
#define END 265
#define TURN_ON 266
#define TURN_OFF 267
#define TOGGLE 268
#define ACTIVATE 269
#define SECONDS 270
#define MINUTES 271
#define HOURS 272
#define GT 273
#define LT 274
#define EQ 275
#define ASSIGN 276
#define IDENTIFIER 277
#define NUMBER 278




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 14 "parser.y"
{
    int number;
    char* string;
    ASTNode* node;
    ProgramNode* program;
    RuleNode* rule;
    ActionNode* action;
    NumberNode* numNode;
    IdentifierNode* idNode;
    BinaryOpNode* binOp;
}
/* Line 1529 of yacc.c.  */
#line 107 "parser.tab.hpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

