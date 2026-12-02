#include <stdio.h>

void printPrimeFactors(long long number) {
    int first = 1;
    long long divisor = 2;

    if (number == 1) {
        printf("1");
        return;
    }

    while (divisor <= number / divisor) {
        int exponent = 0;
        while (number % divisor == 0) {
            number /= divisor;
            exponent++;
        }

        if (exponent > 0) {
            if (!first) {
                printf(" * ");
            }
            printf("%lld", divisor);
            if (exponent > 1) {
                printf("^%d", exponent);
            }
            first = 0;
        }

        divisor = (divisor == 2) ? 3 : divisor + 2;
    }

    if (number > 1) {
        if (!first) {
            printf(" * ");
        }
        printf("%lld", number);
    }
}

int main(void) {
    long long firstNumber, secondNumber;
    long long firstRemainder, secondRemainder;
    long long lcm = 1;
    long long divisor = 2;

    printf("Enter two positive integers: ");
    if (scanf("%lld %lld", &firstNumber, &secondNumber) != 2 ||
        firstNumber <= 0 || secondNumber <= 0) {
        printf("Please enter two positive integers.\n");
        return 1;
    }

    printf("Prime factors of %lld: ", firstNumber);
    printPrimeFactors(firstNumber);
    printf("\n");

    printf("Prime factors of %lld: ", secondNumber);
    printPrimeFactors(secondNumber);
    printf("\n");

    firstRemainder = firstNumber;
    secondRemainder = secondNumber;

    while (divisor <= firstRemainder / divisor ||
           divisor <= secondRemainder / divisor) {
        int firstExponent = 0;
        int secondExponent = 0;
        int highestExponent;

        while (firstRemainder % divisor == 0) {
            firstRemainder /= divisor;
            firstExponent++;
        }
        while (secondRemainder % divisor == 0) {
            secondRemainder /= divisor;
            secondExponent++;
        }

        highestExponent = firstExponent > secondExponent
            ? firstExponent : secondExponent;
        while (highestExponent > 0) {
            lcm *= divisor;
            highestExponent--;
        }

        divisor = (divisor == 2) ? 3 : divisor + 2;
    }

    if (firstRemainder == secondRemainder) {
        lcm *= firstRemainder;
    } else {
        lcm *= firstRemainder;
        lcm *= secondRemainder;
    }

    printf("LCM prime factors: ");
    printPrimeFactors(lcm);
    printf("\nLCM = %lld\n", lcm);

    return 0;
}
