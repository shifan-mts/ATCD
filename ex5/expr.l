%{
#include "expr.tab.h"
#include <string.h>
%}

%%

[0-9]+                      { yylval.str = strdup(yytext); return NUMBER; }
[a-zA-Z_][a-zA-Z0-9_]*      { yylval.str = strdup(yytext); return ID; }

"+"                         { return PLUS; }
"-"                         { return MINUS; }
"*"                         { return MUL; }
"/"                         { return DIV; }
"("                         { return LPAREN; }
")"                         { return RPAREN; }

[ \t\n]+                    { /* skip whitespace */ }

.                           { return yytext[0]; }

%%
