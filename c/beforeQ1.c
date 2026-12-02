#include <stdio.h>

int main(void) {
    
   float fare = 0; 
   int km = 0;

    printf("Enter the distance in km: ");
    scanf("%d", &km);
    if (km <= 2){
        fare = 5;
    }
    else{
        fare = 5 + (km-2)*1.5;
    }
    printf("The fare is: %.2f\n", fare);
    return 0;
}
