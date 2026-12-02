#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<string, int> age;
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
    return 0;
}