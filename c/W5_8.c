// #include <stdio.h>

// int main() {


//     int n, max;
//     printf("Enter the number of students: ");
//     scanf("%d", &n);

//     for(int i=n; i!=0; i/10){
//         int digit = i % 10;
//         if(digit > max){
//             max = digit;
//         }
// printf("The largest digit in %d is %d", n, max);
// return 0;
// }

#include <stdio.h>
int main() {

    int n, max = 0;
    printf("Enter the number of students: ");
    scanf("%d", &n);
    int i = n;
    while(i!=0){
        int digit = i%10;
        if(digit > max){
            max = digit;
        }
        i/=10;
    }
    printf("The largest digit in %d is %d", n, max);
    return 0;
}