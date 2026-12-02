#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    unordered_map<string, int> age;
    age["sara"] = 20;
    age["tom"] = 25;
    age["ali"] = 31;

    string name;
    cout << "Enter a name: ";
    cin >> name;

    if(age.count(name) > 0){
        cout << age[name] << '\n';

    }else{
        cout << "Not found\n";

    }
    cout << age.size() << "\n";
    for(auto p : age){
    cout << p.first << " " << p.second << "\n";
    }
    return 0;
}