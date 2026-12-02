#include <stdio.h>

void reverseArray(int arr[], int n) {

    for(int i=0; i<n/2; i++){
        int temp = arr[i];
        arr[i] = arr[n-i-1];
        arr[n-i-1] = temp;
    }

}
int main(void) {
    
    int arr[100], n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for(int i=0; i<n; i++){
        printf("Enter element %d: ", i+1);
        scanf("%d", &arr[i]);
    }

    reverseArray(arr, n);
    for(int i=0; i<n; i++){
        printf("%d ", arr[i]);
    }

    return 0;
}
