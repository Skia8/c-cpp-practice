#include <stdio.h>

int main(void) {
    int num = 0;
    int mult = 0;
    int result =0;
    printf("Enter a number: ");
    scanf("%d", &num);
    for(mult; mult<=10; mult++){
        result = num*mult;
        printf("%d\n", result);
    }
    return 0;
}
