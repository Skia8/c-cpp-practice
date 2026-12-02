#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    
    int n;

    cout << "Enter the number of elements: ";
    cin >> n;

    vector<int> arr(n);

    for(int i=0; i<n; i++){
        cout << "Enter element " << i+1 << ": ";
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    for(int x : arr){
    cout << x << " ";
    }
    cout << '\n';

    sort(arr.begin(), arr.end(), greater<int>());

    for(int x : arr){
    cout << x << " ";
    }

    return 0;
}