#include <stdio.h>
#include <ctype.h>
#include <string.h>

void encrypt(char *s, int shift){

    shift %= 26;

    for (; *s != '\0'; s++) {
        if(*s >= 'a' && *s <= 'z'){
            *s = (*s - 'a' + shift + 26) % 26 + 'a';
        
        }else if (*s >= 'A' && *s <= 'Z') {
            *s = (*s - 'A' + shift + 26) % 26 + 'A';
        }

        
    }

}

void decrypt(char s[], int shift){

    encrypt(s, -shift);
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
