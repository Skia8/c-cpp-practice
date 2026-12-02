#include <stdio.h>

int main(void) {
    int n, i, j, isPrime;
    printf("Enter an integer: ");
    scanf("%d", &n);
    printf("prime numbers up to %d are: ", n);
    for (i = 2; i<=n; i++){
        isPrime=1;
        for(j=2; j<=i/2; j++){
            if(i%j==0){
                isPrime=0;
                break;
            }
        }
        if(isPrime){
            printf("%d ", i);
        }
    }   
    return 0;
}
