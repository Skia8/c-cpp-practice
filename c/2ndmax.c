// 2nd largest in an array

#include <stdio.h>

int secondlargest(const int arr[], int n) {
    if (n < 2) {
        return 0;
    }

    int max = arr[0];
    int secmax = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            secmax = max;
            max = arr[i];
        } else if (arr[i] > secmax && arr[i] != max) {
            secmax = arr[i];
        }
    }

    return secmax;
}

int main(void) {
    int arr[] = {12, 35, 1, 10, 34, 35};
    int n = sizeof(arr) / sizeof(arr[0]);
    int result = secondlargest(arr, n);

    printf("Second largest element: %d\n", result);
    return 0;
}
