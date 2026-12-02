#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int getcompchoice(){
    return (rand() % 3) + 1;

}
int getuserchoice(){
    int choice = 0;
do{
    printf("Choose an option\n");
    printf("1. ROCK\n2. PAPER\n3. SCISSORS\nEnter your choice: ");
    scanf("%d", &choice);


}
while(choice <1 || choice>3);
}

void checkwinner(int userchoice, int compchoice){
    if(userchoice == compchoice){
        printf("It's a tie!\n");
    }
    else if((userchoice == 1 && compchoice == 3) || (userchoice == 2 && compchoice == 1) || (userchoice == 3 && compchoice == 2)){
        printf("You win!\n");
    }
    else{
        printf("Computer wins!\n");
    }

}


int main(void) {

    srand(time(NULL));

    printf("Welcome to Rock Paper Scissors!\n");

    int userchoice = getuserchoice();
    int compchoice = getcompchoice();
 
    switch(userchoice){
        case 1:
            printf("You chose ROCK\n");
            break;
        case 2:
            printf("You chose PAPER\n");
            break;
        case 3:
            printf("You chose SCISSORS\n");
            break;
    }
    switch(compchoice){
        case 1:
            printf("Computer chose ROCK\n");
            break;
        case 2:
            printf("Computer chose PAPER\n");
            break;
        case 3:
            printf("Computer chose SCISSORS\n");
            break;
    }

    checkwinner(userchoice, compchoice);


    return 0;
}
