%{
#include <stdio.h>
#include <string.h>

// List of C keywords to compare
char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while", NULL
};

int isKeyword(char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}
%}

%%

[ \t\n]+               { /* Ignore whitespace */ }
"//".*                 { /* Skip single-line comments */ }
\/\*([^*]|\*+[^\/])*\*\/   { /* Skip multi-line comments */ }

[a-zA-Z_][a-zA-Z0-9_]* {
    if (isKeyword(yytext))
        printf("<KEYWORD> %s\n", yytext);
    else
        printf("<IDENTIFIER> %s\n", yytext);
}

[0-9]+\.[0-9]+         { printf("<FLOAT CONSTANT> %s\n", yytext); }
[0-9]+                 { printf("<INTEGER CONSTANT> %s\n", yytext); }

"=="|"!="|"<="|">="|"<"|">" {
    printf("<RELATIONAL OPERATOR> %s\n", yytext);
}

"="|"\\+"|"-"|"\\*"|"/" {
    printf("<OPERATOR> %s\n", yytext);
}

";"|","|"("|")"|"{"|"}" {
    printf("<PUNCTUATION> %s\n", yytext);
}

.                      { printf("<UNKNOWN> %s\n", yytext); }

%%

int main() {
    yylex();
    return 0;
}

int yywrap() {
    return 1;
}
