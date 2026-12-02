#include <stdio.h>

int main(void) {
    int num = 0;
    printf("Enter a Number: \n");
    scanf("%d", &num);
    if(num%5==0){
        
        if(num%2 == 0){
            printf("Its even and divisible by 5"); 
        }
        else{
            printf("Its not even but its divisible by 5 \n");
        }
    }
    else if(num%2==0){
        printf("Its divisible by 2 only");
    }
    else{
        printf("Its not divisible by either");
    }

    return 0;
}
