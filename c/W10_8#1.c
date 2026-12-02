#include <stdio.h>
#include <ctype.h>
#include <string.h>

void encrypt(char s[], int shift){

    shift = shift % 26;

    for(int i=0; i<strlen(s); i++){
        if(islower(s[i])){
            s[i] = (s[i] - 'a' + shift) % 26 + 'a';
        
        }else if(isupper(s[i])){
            s[i] = (s[i] - 'A' + shift) % 26 + 'A';

        }
    }

}

void decrypt(char s[], int shift){
    shift %= 26;
    encrypt(s, 26 - shift);
}

int main(void)  {
    char s[100];
    int shift;

    printf("Enter a string (no spaces): ");
    scanf("%99s", s);

    printf("Enter the shift: ");
    scanf("%d", &shift);

    encrypt(s, shift);
    printf("Encrypted ver: %s\n", s);

    decrypt(s, shift);
    printf("Decrypted ver: %s\n", s);
    
    return 0;
}
