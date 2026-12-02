#include <stdio.h>
#include <stdbool.h>


int main(void) {
    float price = 10.00;
    bool IsStudent = false; //10% discount
    bool IsSenior = false; //20% discount

    if (IsStudent==true){
        if(IsSenior){
            printf("you get a student discount of 10%%\n");
            printf("you get a senior discount of 20%%\n");
            price *=0.7;
        }
        else{
            printf("you get a student discount of 10%%\n");
            price *=0.9;
        
        }
    }
    else{
        if(IsSenior){
            printf("you get a senior discount of 20%%\n");
            price *=0.8;
        }
        else{
            printf("you get no discount\n");
        }
    
    }
    printf("%.2f", price);
    return 0;
}
