#include <stdio.h>

int main() {
    
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    
    if(num %5==0 && num %11==0){
        printf("The number is divisible by 5 and 11");
    }
    else if(num %5==0){
        printf("The number is divisble by 5 only");
        
    }
    else if(num %11==0){
        printf("The number is divisible by 11 only");
    }
    else{
        printf("The number is not divisble by 5 nor by 11");
    }

    return 0;
}
