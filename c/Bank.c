#include <stdio.h>

void checkbalance(float balance){
    if(balance < 0){
        printf("Your balance is negative: %.2f\n", balance);
    } else {
        printf("Your balance is: %.2f\n", balance);
    }

}
float deposit(float balance){
    float amount = 0.0f;
    printf("Enter the amount to be deposited: ");
    scanf("%f", &amount);
    balance += amount;
    printf("Deposit successful. Your new balance is: %.2f\n", balance);
    return balance;
}
float withdraw(float balance){
    float amount = 0.0f;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);
    if(amount > balance){
        printf("Insufficient funds. Your balance is: %.2f\n", balance);
    } else {
        balance -= amount;
        printf("Withdrawal successful. Your new balance is: %.2f\n", balance);
    }
    return balance;
}


int main(void) {
    int choice = 0;
    float balance = 0.0f;

    printf("*** WELCOME TO THE BANK ***\n");

    do {
        printf("\nSelect an option:\n");
        printf("\n1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Exit\n");
        printf("\nEnter Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkbalance(balance);
                break;
            case 2:
                balance = deposit(balance);
                break;
            case 3:
                balance = withdraw(balance);
                break;
            case 4:
                printf("Thank you for using the bank.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}
