#include <iostream>
using namespace std;

int main() {
    int n, target;
    cin >> n;
    int arr[100]; // assuming n <= 100
    for(int i = 0; i < n; i++) cin >> arr[i];
    cin >> target;

    bool found = false;
    for(int start = 0; start < n; start++) {
        int sum = 0;
        for(int end = start; end < n; end++) {
            sum += arr[end];
            if(sum == target) {
                cout << "Sum found between indexes " << start << " and " << end << endl;
                found = true;
                break;
            }
        }
        if(found) break;
    }
    if(!found) cout << "No subarray found" << endl;
    return 0;
}