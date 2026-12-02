// #include <stdio.h>

// int main() {

//     int n, a = 0, b = 1, next;
//     printf("Enter number of terms: ");
//     scanf("%d", &n);
//     for(int i = 1 ; i <= n ; i++ ){
//         printf("%d ", a);
//         next = a + b;
//         a = b;
//         b = next;
//     }


// return 0;
// }
#include <stdio.h>

int main() {

    int n, a = 0, b = 1, next;
    printf("Enter number of terms: ");
    scanf("%d", &n);
    int i = 0;
    while(i < n) {
        printf("%d ", a);
        next = a + b;
        a = b;
        b = next;
        i++;
    }

return 0;
}