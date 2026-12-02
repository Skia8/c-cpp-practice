//printing square numbers from 1 to 10
// #include <stdio.h>
// int square(int x) {
//     return x * x;
// }
// int main(void) {
//     for(int i=1; i<=10; i++){
//         printf("The square of %d is %d\n", i, square(i));
//     }
//     return 0;
// }

//funtion taking 2 inputs and outputing the maximum of the two
// #include <stdio.h>
// int max(int a, int b) {
//     if(a > b) {
//         return a;
//     } else {
//         return b;
//     }
// }
// int main(void) {
//     int num1, num2;
//     printf("Enter two numbers: ");
//     scanf("%d %d", &num1, &num2);
//     printf("The maximum of %d and %d is %d\n", num1, num2, max(num1, num2));
//     return 0;
// }

//function that prints a 4 line message and to be called 5 times
// #include <stdio.h>
// void printMessage() {
//     printf("Hello\n");
//     printf("Welcome to programming in C.\n");
//     printf("We hope you have fun learning\n");
//     printf("Don't forget to practice regularly\n");
// }
// int main(void){
//     for(int i=0; i<5; i++){
//         printMessage();
//     }
// }

// function int getFive(void) that takes no parameters and returns the value 5. Call it from main() and print result
// #include <stdio.h>
// int get5(void){
//     return 5;
// }
// int main(void){
//     int result = get5();
//     printf("The value returned by get5() is: %d\n", result);
//     return 0;
// }

//a function void showDouble(int n) that prints twice the value it receives. Call it from main() with a number entered by the user
// #include <stdio.h>
// void showDouble(int n){
//     printf("Twice the value of %d is: %d\n", n, n*2);
// }
// int main(void){
//     int num;
//     printf("Enter a number to double: ");
//     scanf("%d", &num);
//     showDouble(num);
//     return 0;
// }

//function maximum that takes three double values and returns the largest. Read three numbers in main() and print the largest.
#include <stdio.h>
double maximum(double a, double b, double c){
    if(a>b && a>c){
        return a;
    } else if(b>c){
        return b;
    }else {
        return c;

    }
}
double main(void){
    double num1, num2, num3;
    printf("Etner 3 numbers: ");
    scanf("%lf %lf %lf", &num1, &num2, &num3);
    double max = maximum(num1, num2, num3);
    printf("The maximum of %.2lf, %.2lf and %.2lf is: %.2lf\n", num1, num2, num3, max);
    return 0;
}