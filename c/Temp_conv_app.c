#include <stdio.h>

int main(void) {
    
    char choice = '\0';
    float fahrenheit = 0.0f;
    float celsius = 0.0f;

    printf("Temperature Conversion Application\n");
    printf("C. Celsius to fahhrenheit\n");
    printf("F. Fahrenheit to Celsius\n");
    printf("Enter your choice: ");
    scanf("%c", &choice);
    if(choice == 'C' ){
        printf("Enter the temperature in Celsius: ");
        scanf("%f", &celsius);
        fahrenheit = (celsius * 9/5) + 32;
        printf("%.1f celsius is equal to %.1f fahrenheit\n", celsius, fahrenheit);
    
    } else if(choice == 'F'){
        printf("Enter the temperature in Fahrenheit: ");
        scanf("%f", &fahrenheit);
        celsius = (fahrenheit - 32) * 5/9;
        printf("%.1f fahrenheit is equal to %.1f celsius\n", fahrenheit, celsius);

    } else {
        printf("Invalid choice. Please enter C or F.\n");
    }
    return 0;
}
