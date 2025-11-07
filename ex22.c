#include<stdio.h>
#include<string.h>

int match(const char *re,const char *str){
if(*re == "\0" && *str=="\0") return 1;

if(*(re+1) == "*"){
    return match(re+2,str) ||
    (*re==*str || (*re=="." && *str) && match(re,str+1));
}
}

int main(){
    char regex[100],input[100];

    printf("enter the regular expression:");
    scanf("%s",regex);

    printf("enter input string:");
    scanf("%s",input);

    match(regex, input) ? printf("Accepted\n") :
    printf("Rejected\n");
}