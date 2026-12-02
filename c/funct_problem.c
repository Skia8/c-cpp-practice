#include <stdio.h>
//print prime numbers to n
int main(void) {
    int n, i, j, isPrime;
    printf("Enter a positive integer: ");
    scanf("%d", &n);
    printf("Prime numbers up to %d are: ", n);
    for(i = 2; i <= n; i++) {
        isPrime = 1; 
        for(j = 2; j <= i / 2; j++) {
            if(i % j == 0) {
                isPrime = 0; 
                break;
            }
        }
        if(isPrime) {
            printf("%d ", i);
        }
    }
    return 0;
}
