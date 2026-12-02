#include <stdio.h>

int main(void) {
    

    int n, rev=0;
    printf("Enter a number to be checked: ");
    scanf("%d", &n);

    for(int i=n; i!=0; i/=10){
        rev = rev*10+i%10;

    }
    if(rev==n){
        printf("The number %d is a palindrome", n);
        
    }
    else{
        printf("The nunber %d is not a palindrome", n);
        
    }

    return 0;
}
