#include <iostream>
#include <string>
#include <cctype>
using namespace std;

bool longEnough(const string& pass){
    return pass.size() >=8;
}

bool hasUpper(const string& pass){
    int count = 0;

    for(int i=0; i<pass.size(); i++){
        if(isupper(pass[i])){
            count++;
        }
    }
    return count;
}
bool hasLower(const string& pass){
    int count = 0;

    for(int i=0; i<pass.size(); i++){
        if(islower(pass[i])){
            count++;
        }
    }
    return count;
}
bool onlyAlnum(const string& pass){
    int count = 0;

    for(int i=0; i<pass.size(); i++){
        if(!isalnum(pass[i])){
            return false;
        }
    }
    return true;
}
bool hasDigit(const string& pass){
    int count = 0;

    for(int i=0; i<pass.size(); i++){
        if(isdigit(pass[i])){
            count++;
        }
    }
    return count;

}
bool noTripleRepeat(const string& pass){

    for(int i=0; i<pass.size(); i++){
        if(pass[i+1] != '\0' && pass[i] == pass[i+1] && pass[i] == pass[i+2]){
            return 0;
        }
    }
    return 1;
}
bool noUsername(const string& pass, const string& user){

    int pl = pass.size();
    int ul = user.size();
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
int main() {
    string pass;
    string user;
    bool valid = true;
    cout << "Enter your username: ";
    cin >> user;

    cout << "Enter your password: ";
    cin >> pass;

    if(!longEnough(pass)){
        cout << "Must contain at least 8 characters \n";
        valid = 0;
    }

    if(!hasUpper(pass)){
        cout << "Must contain at least 1 uppercase letter\n";
        valid = 0;

    }

    if(!hasLower(pass)){
        cout << "Must contain at least 1 lower letter\n";
        valid = 0;
    }

    if(!onlyAlnum(pass)){
        cout << "Can only contain letters and numbers\n";
        valid = 0;
    }

    if(!hasDigit(pass)){

        cout << "Must contain at least 1 number\n";
        valid = 0;
    }
    if(!noTripleRepeat(pass)){

        cout << "Too many identical characters in a row\n";
        valid = 0;
    }
    if(!noUsername(pass, user)){

        cout << "Password cant contain username\n";
        valid = 0;
    }
    if(valid){
        cout << "Valid password\n";
    }

    return 0;
}
