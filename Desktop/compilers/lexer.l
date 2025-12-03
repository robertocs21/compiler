%{
#include <string>
#include "ast.h"
#include "parser.tab.h"

extern int yylineno;
%}

%option noyywrap
%option yylineno

%%

"WHEN"              { return WHEN; }
"IF"                { return IF; }
"THEN"              { return THEN; }
"AND"               { return AND; }
"OR"                { return OR; }
"FOR"               { return FOR; }
"DO"                { return DO; }
"END"               { return END; }

"turn_on"           { yylval.string = strdup(yytext); return TURN_ON; }
"turn_off"          { yylval.string = strdup(yytext); return TURN_OFF; }
"toggle"            { yylval.string = strdup(yytext); return TOGGLE; }
"activate"          { yylval.string = strdup(yytext); return ACTIVATE; }

"seconds"           { return SECONDS; }
"minutes"           { return MINUTES; }
"hours"             { return HOURS; }

[a-zA-Z_][a-zA-Z0-9_]*  { 
    yylval.string = strdup(yytext); 
    return IDENTIFIER; 
}

[0-9]+              { 
    yylval.number = atoi(yytext); 
    return NUMBER; 
}

">"                 { return GT; }
"<"                 { return LT; }
"=="                { return EQ; }
"="                 { return ASSIGN; }

"("                 { return '('; }
")"                 { return ')'; }
"{"                 { return '{'; }
"}"                 { return '}'; }

[ \t]+              { /* ignorar espacios y tabs */ }
\n                  { /* ignorar saltos de línea */ }
"//".*              { /* comentarios de línea */ }

.                   { 
    printf("Carácter no reconocido: %s en línea %d\n", yytext, yylineno); 
}

%%