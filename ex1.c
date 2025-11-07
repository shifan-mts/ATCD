#include <stdio.h>
#include <string.h>

int main() {
    int transition[10][10], final[10];
    char symbols[10], input[100];
    int numStates, numSymbols, startState, currentState;

    printf("States count: ");
    scanf("%d", &numStates);

    printf("Symbol count: ");
    scanf("%d", &numSymbols);

    printf("Enter symbols: ");
    for (int i = 0; i < numSymbols; i++)
        scanf(" %c", &symbols[i]);

    printf("\nEnter transition table (write next state numbers):\n");
    for (int s = 0; s < numStates; s++)
        for (int i = 0; i < numSymbols; i++)
            scanf("%d", &transition[s][i]);

    printf("\nStart state: ");
    scanf("%d", &startState);

    printf("Enter final states (1 = final, 0 = not final):\n");
    for (int s = 0; s < numStates; s++)
        scanf("%d", &final[s]);

    printf("\nInput string: ");
    scanf("%s", input);

    currentState = startState;
    
    for (int i = 0; input[i] != '\0'; i++) {
        int found = -1;
        for (int j = 0; j < numSymbols; j++)
            if (symbols[j] == input[i]) found = j;

        if (found == -1) {
            printf("Invalid symbol: %c\n", input[i]);
            return 0;
        }
        currentState = transition[currentState][found];
    }

    (final[currentState]) ? printf("\nAccepted\n") : printf("\nRejected\n");
}
