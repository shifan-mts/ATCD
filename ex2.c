#include <stdio.h>
#include <string.h>

// regex matcher function
int match(const char *re, const char *str) {

    // ✅ both reached end → ACCEPT
    if (*re == '\0' && *str == '\0') return 1;

    // ✅ '*' operator: zero or more occurrences
    if (*(re + 1) == '*') {
        return match(re + 2, str) ||                     // zero occurrences
               ((*re == *str || (*re == '.' && *str)) &&
                match(re, str + 1));                     // one/more occurrences
    }

    // ✅ '|' operator (alternation)
    const char *orPos = strchr(re, '|');
    if (orPos != NULL) {
        char left[100], right[100];
        strncpy(left, re, orPos - re);
        left[orPos - re] = '\0';
        strcpy(right, orPos + 1);
        return match(left, str) || match(right, str);
    }

    // ✅ match single char or dot (.)
    if ((*re == *str) || (*re == '.' && *str))
        return match(re + 1, str + 1);

    return 0;
}

int main() {
    char regex[100], input[100];

    printf("Enter Regular Expression: ");
    scanf("%s", regex);

    printf("Enter Input String: ");
    scanf("%s", input);

    match(regex, input) ? 
        printf("Accepted\n") : 
        printf("Rejected\n");
}
