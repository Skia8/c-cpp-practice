#include <stdio.h>
#include <string.h>
#include <ctype.h>

void encrypt(char s[], int shift){

    char Alpha[] = "abcdefghijklmnopqrstuvwxyz";
    char upperAlpha[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    shift %= 26;

    for(int i=0; i<strlen(s); i++){

        if(islower(s[i])){
            int p = s[i] - 'a';
            s[i] = Alpha[(p + shift) % 26];
        }else if(islower(s[i])){
            int p = s[i] - 'A';
            s[i] = upperAlpha[(p + shift) % 26];

        }
    }
}

void decrypt(char s[], int shift){
    shift %=26;
    encrypt(s, 26-shift);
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
