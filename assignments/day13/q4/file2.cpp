#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int arr[100];
    for(int i = 0; i < n; i++) cin >> arr[i];

    for(int i = 0; i < n; i++) {
        int sumLeft = 0, sumRight = 0;
        for(int j = 0; j < i; j++) sumLeft += arr[j];
        for(int j = i+1; j < n; j++) sumRight += arr[j];
        if(sumLeft == sumRight) {
            cout << i << endl;
            return 0;
        }
    }
    cout << -1 << endl;
    return 0;
}