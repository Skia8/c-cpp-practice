//counting the numbers of digits in an integer entered
#include <stdio.h>

// int main(void){

//     int num;
//     int count = 0;

//     printf("Enter a num: ");
//     scanf("%d", &num);

//     int original = num;
//     while(num>0){

//         count++;
//         num = num/10;

//     }
//     printf("The number %d has %d digits\n", original, count);

// }

int main(void){

    int num;
    int count = 0;
    printf("Enter a num: ");
    scanf("%d", &num);
    for(int i = num; i > 0; i /= 10) {
        count++;
    }
    printf("The number %d has %d digits\n", num, count);
    return 0;
}