#include <stdio.h>
#include <string.h>

IsPalindrome(char s[]){

    int n = strlen(s);

        for(int i=0; i<n/2; i++){
        if(s[i] != s[n-1-i]){
            return 0;
        }
    }
    return 1;
}

int main(void) {
    

    return 0;
}
