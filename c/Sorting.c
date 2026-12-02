#include <stdio.h>

void bubblesort(int arr[], int n){
    int limit = n-1;

    while(limit>0){
        int last_swapI = 0;

        for(int i=0; i<limit; i++){
            if(arr[i]>arr[i+1]){
                int temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;

                last_swapI=i;
            }
        }
        limit = last_swapI;
    }
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    bubbleSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}