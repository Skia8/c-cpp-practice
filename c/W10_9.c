#include <stdio.h>
#include <string.h>
#include <ctype.h>

int numofchar(char pass[]){
    int count = 0;

    for(int i=0; pass[i] != '\0'; i++){
        count++;
    }
    return count;
}

int uppercase(char pass[]){
    int count = 0;

    for(int i=0; pass[i] != '\0'; i++){
        if(isupper(pass[i])){
            count++;
        }
    }
    return count;
}

int lowercase(char pass[]){
    int count = 0;

    for(int i=0; pass[i] != '\0'; i++){
        if(islower(pass[i])){
            count++;
        }
    }
    return count;
}

int alphanum(char pass[]){
    int count = 0;

    for(int i=0; pass[i] != '\0'; i++){
        if(isalnum(pass[i])){
            count++;
        }
    }
    return count;
}
int hasDigit(char pass[]){

    for(int i=0; pass[i] != '\0'; i++){
        if(isdigit(pass[i])){
            return 1;
        }
    }
    return 0;
}

int no3repeats(char pass[]){

    for(int i=0; pass[i] != '\0'; i++){
        if(pass[i+1] != '\0' && pass[i] == pass[i+1] && pass[i] == pass[i+2]){
            return 0;
        }
    }
    return 1;
}

int NoUsername(char pass[], char user[]){

    int pl = strlen(pass);
    int ul = strlen(user);
    for(int i=0; i+ul <= pl; i++){
        int j=0;
        while(j<ul && pass[i+j] == user[j]){
            j++;
        }
        if(j==ul){
            return 0;
        }
    }
    return 1;
}
int main(void) {

    char pass[20], user[20];
    int valid=1;
    
    printf("Enter your username: ");
    scanf("%s", user);
    
    printf("Enter your password: ");
    scanf("%s", pass);

    if(numofchar(pass)<8){

        printf("Must contain at least 8 characters\n");
        valid = 0;
    }
    if(uppercase(pass)<1){
        
        printf("Must contain at least 1 uppercase letter\n");
        valid = 0;
    }
    if(lowercase(pass)<1){
        
        printf("Must contain at least 1 lowercase letter\n");
        valid = 0;
    }
    if(!alphanum(pass)){
        
        printf("Can only contain letters and numbers\n");
        valid = 0;
    }
    if(!hasDigit(pass)){

        printf("Must contain at least 1 number\n");
        valid = 0;
    }
    if(!no3repeats(pass)){

        printf("Too many identical characters in a row\n");
        valid = 0;
    }
    if(!NoUsername(pass, user)){

        printf("Password cant contain username\n");
        valid = 0;
    }
    if(valid){
        printf("Valid password");
    }
    return 0;
}
