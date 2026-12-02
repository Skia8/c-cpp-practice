#include <stdio.h>

int main() {
    
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);

    int i=1;
    int result;

    while(num>0 && i<=10){
        result = i*num;
        i++;
        printf("%d\n", result);
        
    }

    return 0;
}
