#include <stdio.h>
#include <string.h>


int main(void) {
    
char x[10], y[10], tg[30];
printf("Enter 2 words seperated by a space: ");
scanf("%s %s", x, y);

    if(strcmp(x,y)<=0){
        printf("%s %s", x, y);
    }else{
        printf("%s %s", y, x);

    }


    return 0;
}
