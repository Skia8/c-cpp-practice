#include <stdio.h>
#include <string.h>
#include <ctype.h>

void countTypes(char s[]){

    int upper=0, lower=0, digit=0, other=0;
    int n = strlen(s);
    
    for(int i=0; i<n; i++){
        if(isupper(s[i])){  
            upper++;
        }else if(islower(s[i])){
            lower++;
        }else if(isdigit(s[i])){
            digit++;
        }else{
            other++;
        }
    }
printf("Upper: %d\n", upper);
printf("Lower: %d\n", lower);
printf("Digits: %d\n", digit);
printf("Other: %d\n", other);
}



int main(void) {
    char s[100];
    
    printf("Enter a string (no spaces): ");
    scanf("%99s", s);

    countTypes(s);

    return 0;
}
