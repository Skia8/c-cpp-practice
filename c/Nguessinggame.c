#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int main(void) {
    

    srand(time(NULL));

    int guess = 0;
    int tries = 0;
    int min = 1;
    int max = 100;
    int answer = rand() % (max - min + 1) + min;
    
    do{
        printf("Guess a number between %d and %d: ", min, max);
        scanf("%d", &guess);
        tries++;
        
        if (guess < answer){
            printf("Too low! try again\n");
        
        
        }
        else if (guess > answer){
            printf("Too high! try again\n");
        }

    }while(guess != answer);
    printf("The answer is %d\n", answer);
    printf("It took u %d tries\n", tries);

    return 0;
}
