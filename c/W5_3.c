#include <stdio.h>

int main() {
    
    int n, rev = 0;
    printf("Enter a Number: ");
    scanf("%d", &n);

    for(int i=n; i != 0; i/=10 ){
        rev = rev * 10 + i % 10;
    }
    
    printf("The reverse of %d is %d", n, rev);





        // int n, rev = 0;
    // printf("Enter a Number: ");
    // scanf("%d", &n);

    // int i = n;
    // while(i!=0){
    //     rev = rev * 10 + i % 10;
    //     i/=10;

    // }
    // printf("The reverse of %d is %d", n, rev);


    return 0;
}
