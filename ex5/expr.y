%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int temp_count = 0;

char* new_temp() {
    char* temp = (char*)malloc(8);
    sprintf(temp, "t%d", temp_count++);
    return temp;
}

void emit(char* res, char* arg1, char op, char* arg2) {
    printf("%s = %s %c %s\n", res, arg1, op, arg2);
}

void emit_assign(char* res, char* val) {
    printf("%s = %s\n", res, val);
}
%}

%union {
    char* str;
}

%token <str> NUMBER ID
%token PLUS MINUS MUL DIV LPAREN RPAREN
%type <str> expr

%%
stmt:
    expr { printf("Result in: %s\n", $1); }
;

expr:
      expr PLUS expr   { char* temp = new_temp(); emit(temp, $1, '+', $3); $$ = temp; }
    | expr MINUS expr  { char* temp = new_temp(); emit(temp, $1, '-', $3); $$ = temp; }
    | expr MUL expr    { char* temp = new_temp(); emit(temp, $1, '*', $3); $$ = temp; }
    | expr DIV expr    { char* temp = new_temp(); emit(temp, $1, '/', $3); $$ = temp; }
    | LPAREN expr RPAREN { $$ = $2; }
    | NUMBER           { $$ = $1; }
    | ID               { $$ = $1; }
;
%%

int main() {
    yyparse();
    return 0;
}

int yyerror(const char* s) {
    fprintf(stderr, "Error: %s\n", s);
    return 0;
}
