#include <stdio.h>

int main(void) {

    int item_cost = 0;
    int item_sell = 0;
    

    printf("Enter the cost: \n");    
    scanf("%d", &item_cost);

    printf("Enter the selling price: \n");
    scanf("%d", &item_sell);

    int difference = item_sell - item_cost;
    
    if(difference<0){;
        printf("You lost $%d and made no profit", difference*-1);
        
    }
    else{
        printf("you made a profit of %d", difference);
    }

        
        
    
    return 0;
}
