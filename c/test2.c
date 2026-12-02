#include <stdio.h>

int findGCD(int firstNumber, int secondNumber)
{
    while (secondNumber != 0)
    {
        int remainder = firstNumber % secondNumber;
        firstNumber = secondNumber;
        secondNumber = remainder;
    }

    return firstNumber;
}

int main(void)
{
    int firstNumber, secondNumber;
    int gcd;
    long long lcm;

    printf("Enter two positive integers: ");
    if (scanf("%d %d", &firstNumber, &secondNumber) != 2 ||
        firstNumber <= 0 || secondNumber <= 0)
    {
        printf("Please enter two positive integers.\n");
        return 1;
    }

    gcd = findGCD(firstNumber, secondNumber);
    lcm = (long long)(firstNumber / gcd) * secondNumber;

    printf("The LCM of %d and %d is %lld.\n", firstNumber, secondNumber, lcm);
    return 0;
}
