#include <stdio.h>

double avg(int arr[], int n){
    double sum = 0;
    for(int i=0; i<n; i++){
        sum += arr[i];
    }
    return sum/n;
}

int countAbove(int arr[], int n){
    int count = 0;
    double average = avg(arr,n);
    for(int i=0; i<n; i++){
        if(arr[i] > average){
            count++;
        }
    }
    return count;
}

int main(){
    int arr[100], n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    for(int i=0; i<n; i++){
        printf("Enter element %d: ", i+1);
        scanf("%d", &arr[i]);
    }
    printf("AVerage: %.2f\n", avg(arr, n));
    printf("Elements above average: %d", countAbove(arr, n));

}