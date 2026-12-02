#include <stdio.h>
#include <stdbool.h>

int main(void) {
    bool isRunning = true;
    char response = '\0';

    do{

        printf("You are playing a game\n");
        printf("Would you like to continue? (Y = yes, N = no): ");
        scanf(" %c", &response);

        if(response != 'Y' && response != 'y'){
            isRunning = false;
        }

    }while(isRunning);

    printf("You exit the game");
    return 0;
}
