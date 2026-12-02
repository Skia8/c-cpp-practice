#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

double avg(const std::vector<int>& arr, int n){

    double sum = 0;
    for(int i=0; i<arr.size(); i++){
        sum+=arr[i];
    }
    return sum/n;
}
int countAbove(const std::vector<int>& arr, int n){

    int count = 0;
    double average = avg(arr, n);
    for(int i=0; i<arr.size(); i++){
        if(arr[i] > average){
            count++;
        }
    }
    return count;
}

int main(){
    using std::cout;
    using std::cin;
    using std::string;
    using std::vector;

    int n;

    cout << "Enter the number of elements: ";
    cin >> n;

    vector<int> arr(n);

    for (int i=0; i<arr.size(); i++){

        cout << "Enter element" << " " << i+1 << ": ";
        cin >> arr[i];
    }
    cout << "Average: " << std::fixed << std::setprecision(2) << avg(arr, n) << "\n";
    cout << "Elements above average: " << countAbove(arr, n) << "\n";
    return 0;
}