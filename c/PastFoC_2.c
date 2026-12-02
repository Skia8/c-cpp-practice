#include <stdio.h>
#include <stdbool.h>

int main() {
    
    int age;
    printf("Enter your age: ");
    scanf("%d", &age);

    int income;
    

    bool IsEligible;

    if(age >= 18){
        printf("Enter your income: ");
        scanf("%d", &income);
        if(age <= 24 && income >= 30000){
            IsEligible = true;
            printf("Eligible for loan");
        }
        else if(age > 24 && age < 60 && income >= 25000){
            IsEligible = true;
            printf("Eligible for loan");
        }
        else{
            IsEligible = false;
            printf("Not eligible for loan");
        }
    }
    else{
        IsEligible = false;
        printf("Not eligible for loan");
    }
    

    return 0;
}
