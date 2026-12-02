#include <stdio.h>
#include <string.h>
int main() {
    char item[50] = "";
    float price = 0.0f;
    int quantity = 0;
    char currency = '$';
    float total = 0.0f;

    printf("Enter the item name: ");
    fgets(item, sizeof(item), stdin);
    item[strlen(item)-1] = '\0';

    printf("what is the price of each item: ");
    scanf("%f", &price);

    printf("how many items do you want to buy: ");
    scanf("%d", &quantity);
    
    total = price * quantity;
    printf("\nYou have purchased %d %s/s at a price of %.2f each.", quantity, item, price);
    printf("\nYour total is %c%.2f", currency, total);

}