#include  <stdio.h>
#include <string.h>
int main() {
char icode[10][30];
char str[20], opr[10];
int i = 0, r = 1;
printf("\nEnter the set of intermediate code (type 'exit' to stop):\n");

do {
scanf("%s", icode[i]);
} while (strcmp(icode[i++], "exit") != 0);


printf("\nTarget Code Generation");
printf("\n**************************");
i = 0;

do {
strcpy(str, icode[i]);
switch (str[3]) {
case '+': strcpy(opr, "ADD"); break;
case '-': strcpy(opr, "SUB"); break;
case '*': strcpy(opr, "MUL"); break;
case '/': strcpy(opr, "DIV"); break;
default: strcpy(opr, "NOP"); break;
}

printf("\n\tLD R%d, %c", r, str[2]);
printf("\n\tLD R%d, %c", r + 1, str[4]);
printf("\n\t%s R%d, R%d, R%d", opr, r, r, r + 1);
printf("\n\tST %c, R%d", str[0], r); 
r += 2;
} while (strcmp(icode[++i], "exit") != 0);
return 0;
} 