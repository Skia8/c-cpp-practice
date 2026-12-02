#include <iostream>
#include <map>
#include <vector>
#include <set>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for(int i=0; i<n; i++){
        cin >> arr[i];
    }

    map<int, int> freq;
    for(int i=0; i<n; i++){
        freq[arr[i]]++;
    }

    cout << freq.size() << "\n";
    return 0;
}