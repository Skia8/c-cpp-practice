#include <stdio.h>

int isSorted(int arr[], int n){

    for(int i=0; i<n-1; i++){

        if(arr[i]>arr[i+1]){
            return 0;
        }
    }
    return 1;
}

int main(void) {
    
int arr[100], n;
printf("Enter the number of elements: ");
scanf("%d", &n);
for(int i=0; i<n; i++){
    printf("Enter element %d: ", i+1);
    scanf("%d", &arr[i]);
}
printf(isSorted(arr, n) ? "Sorted\n" : "Not sorted\n");
    return 0;
}
