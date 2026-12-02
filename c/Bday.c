#include <stdio.h>
#include <string.h>

void happyBday(char name[], int age){
    printf("\nhappy birthday");
    printf("\nhappy birthday dear %s",name );
    printf("\nhappy birthday");
    printf("\nhappy birthday");
    printf("\nYou're now %d years old\n", age);
}
int main(void) {
    char name[50] = "";
    int age = 0;

    printf("Enter your name? ");
    fgets(name, sizeof(name), stdin);
    name[strlen(name)-1] = '\0';

    printf("Enter your age? ");
    scanf("%d", &age);
    
    happyBday(name, age);
    return 0;
}
