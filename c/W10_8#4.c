#include <stdio.h>
#include <ctype.h>
#include <string.h>

void encryptLower(char s[], int shift){
    for(int i=0; i<strlen(s); i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            s[i] = (s[i] - 'a' + shift) % 26 + 'a';

        }
    }
}

void encryptUpper(char s[], int shift){
    for(int i=0; i<strlen(s); i++){
        if(s[i] >= 'A' && s[i] <= 'Z'){
            s[i] = (s[i] - 'A' +shift) % 26 + 'A';
        }
    }
}

void encrypt(char s[], int shift){
    
    shift %= 26;

    encryptLower(s, shift);
    encryptUpper(s, shift);
}

void decrypt(char s[], int shift){
    
    shift %=26;
    encrypt(s, 26 - shift);
}

int main() {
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
