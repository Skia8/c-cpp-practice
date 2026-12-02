// #include <stdio.h>

// int main() {

// int n, sum=0;
// printf("Enter a number: ");
// scanf("%d", &n);

// for(int i=n; i!=0; i/=10){
//     sum += i%10;
// }
// printf("Sum of digits: %d", sum);
// return 0;
// }
#include <stdio.h>

int main() {

int n, sum=0;
printf("Enter a number: ");
scanf("%d", &n);
int i=n;
while(i!=0){
    sum+=i%10;
    i/=10;
}
printf("Sum of digits: %d", sum);
return 0;
}