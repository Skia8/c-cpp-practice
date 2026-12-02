#include <stdio.h>

int main() {
    
    int bookprice = 12;
    int bookquantity = 0;
    printf("Enter the quantity of books: ");
    scanf("%d", &bookquantity);

    float markerprice = 2.5;
    int markerquantity = 0;
    printf("Enter the quantity of markers: ");
    scanf("%d", &markerquantity);

    int totalprice = (bookprice*bookquantity) + (markerprice*markerquantity);

    printf("The total price is: %d\n", totalprice);


    return 0;
}
