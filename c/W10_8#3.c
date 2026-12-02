#include <stdio.h>
#include <string.h>
#include <ctype.h>

void encrypt(char s[], int shift){

    shift %= 26;

    for(int i=0; i<strlen(s); i++){
        if(s[i]>='a' && s[i]<='z'){
            if(s[i] + shift > 'z'){
                s[i] = s[i] + shift - 26;
            
            }else{
                s[i] = s[i] + shift;
            }
        }else if(s[i]>='A' && s[i]<='Z'){
            if(s[i] + shift > 'Z'){
                s[i] = s[i] + shift - 26;
                
            }else{
                s[i] = s[i] + shift;
            }
        }
    }
}

void decrypt(char s[], int shift){

    shift %= 26;
    encrypt(s, 26 - shift);
}

int main(void) {
    char s[100];
    int shift;

    printf("Enter a string: ");
    scanf("%99s", s);

    printf("Enter shift: ");
    scanf("%d", &shift);

    encrypt(s, shift);
    printf("Encrypted: %s\n", s);

    decrypt(s, shift);
    printf("Decrypted: %s\n", s);

    return 0;
}