#include <stdio.h>
#include <string.h>
#include <ctype.h>

void toggleCase(char s[]){

    for(int i=0; i != '\0'; i++){
        if(isupper(s[i])){
            s[i] = tolower(s[i]);
        }else if(islower(s[i])){
            s[i] = toupper(s[i]);
        }
    }
}

int main(void) {
    char s[100];
    
    printf("Enter a string (no spaces): ");
    scanf("%99s", s);

    toggleCase(s);
    printf("%s", s);
    
    return 0;
}
