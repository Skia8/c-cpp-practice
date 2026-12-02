#include <stdio.h>

int main(void) {
//Read 5 numbers into an array and print them in reverse order.
    int numbers[5];
    printf("Enter 5 numbers:\n");
    for(int i = 0; i < 5; i++) {
        scanf("%d", &numbers[i]);
    }
    printf("Numbers in reverse order:\n");
    for(int i = 4; i >= 0; i--) {
        printf("%d ", numbers[i]);
    }
    return 0;
}
