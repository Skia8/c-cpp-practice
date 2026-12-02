#include <iostream>
#include <set>
using namespace std;

int main() {
    int n;
    cin >> n;

    set<int> arr;
    int x;

    for(int i=0; i<n; i++){
        cout << "Enter element " << i+1 << ": ";
        cin >> x;
        arr.insert(x);
    }

    for(int j : arr){
        cout << j << " ";
    }

    cout << '\n' << arr.size() << '\n';
    return 0;
}