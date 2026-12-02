#include <stdio.h>

int main(void) {
    char op = '\0';
    double num1 = 0.0;
    double num2 = 0.0;
    double result = 0.0;

    printf("Enter num1: ");
    scanf("%lf", &num1);

    printf("Enter the operator: ");
    scanf(" %c", &op);

    printf("Enter num2: ");
    scanf(" %lf", &num2);

    switch(op){
        case '+':
        result = num1 + num2;
            break;

        case '-':
        result = num1 - num2;
            break;

        case '/':
            if(num2 == 0){
                printf("cant divide by zero!\n");
            }
            else{
                result = num1 / num2;
            }
        
            break;

        case '*':
        result = num1 * num2;
            break;

        default:
        printf("Invalid op\n");

    }
    printf("Result is %0.2lf", result);

    return 0;
}