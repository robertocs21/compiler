%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int yylex();
extern int yylineno;
void yyerror(const char* s);

ProgramNode* root = nullptr;
%}

%union {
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

%token WHEN IF THEN AND OR FOR DO END
%token TURN_ON TURN_OFF TOGGLE ACTIVATE
%token SECONDS MINUTES HOURS
%token GT LT EQ ASSIGN
%token <string> IDENTIFIER
%token <number> NUMBER

%type <program> program
%type <rule> rule
%type <node> condition logical_condition comparison action
%type <number> time_value

%left OR
%left AND
%left GT LT EQ

%%

program:
    /* vacío */ { 
        root = new ProgramNode(); 
    }
    | program rule { 
        root->addRule($2); 
    }
    ;

rule:
    WHEN condition THEN action {
        $$ = new RuleNode($2, $4);
    }
    | IF condition THEN action {
        $$ = new RuleNode($2, $4);
    }
    ;

condition:
    logical_condition { $$ = $1; }
    | comparison { $$ = $1; }
    ;

logical_condition:
    condition AND condition {
        $$ = new BinaryOpNode(Operator::LOG_AND, $1, $3);
    }
    | condition OR condition {
        $$ = new BinaryOpNode(Operator::LOG_OR, $1, $3);
    }
    | '(' condition ')' {
        $$ = $2;
    }
    ;

comparison:
    IDENTIFIER GT NUMBER {
        IdentifierNode* id = new IdentifierNode($1);
        NumberNode* num = new NumberNode($3);
        $$ = new BinaryOpNode(Operator::GREATER, id, num);
        free($1);
    }
    | IDENTIFIER LT NUMBER {
        IdentifierNode* id = new IdentifierNode($1);
        NumberNode* num = new NumberNode($3);
        $$ = new BinaryOpNode(Operator::LESS, id, num);
        free($1);
    }
    | IDENTIFIER EQ NUMBER {
        IdentifierNode* id = new IdentifierNode($1);
        NumberNode* num = new NumberNode($3);
        $$ = new BinaryOpNode(Operator::EQUAL, id, num);
        free($1);
    }
    ;

action:
    TURN_ON '(' IDENTIFIER ')' {
        $$ = new ActionNode("turn_on", $3);
        free($3);
    }
    | TURN_OFF '(' IDENTIFIER ')' {
        $$ = new ActionNode("turn_off", $3);
        free($3);
    }
    | TOGGLE '(' IDENTIFIER ')' {
        $$ = new ActionNode("toggle", $3);
        free($3);
    }
    | ACTIVATE '(' IDENTIFIER ')' FOR time_value {
        $$ = new ActionNode("turn_on", $3, $6);
        free($3);
    }
    ;

time_value:
    NUMBER SECONDS {
        $$ = $1;
    }
    | NUMBER MINUTES {
        $$ = $1 * 60;
    }
    | NUMBER HOURS {
        $$ = $1 * 3600;
    }
    ;

%%

void yyerror(const char* s) {
    fprintf(stderr, "Error de sintaxis en línea %d: %s\n", yylineno, s);
}