#include <iostream>
#include <string>
#include <cctype>
using namespace std;

void encrypt(string& s, int shift){
    
    shift = ((shift % 26) + 26) % 26;
    
    for(int i=0; i<s.size(); i++){
        if(islower(s[i])){
            s[i] = (s[i] - 'a' + shift) % 26 + 'a';
        }else if(isupper(s[i])){
            s[i] = (s[i] - 'A' + shift) % 26 + 'A';
        }
    }
}

void decrypt(string& s, int shift){
    shift = ((shift % 26) + 26) % 26;
    encrypt(s, -shift);
}

int main() {
    string s;
    int shift;

    cout << "Enter a string (no spaces): ";
    cin >> s;

    cout << "Enter the shift: ";
    cin >> shift;

    encrypt(s, shift);
    cout << "Encrypted ver: " << s << '\n';

    decrypt(s, shift);
    cout << "Decrypted ver: " << s << '\n';

    return 0;
}
