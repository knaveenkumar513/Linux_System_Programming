#include <iostream>
using namespace std;

int main() {
    int n, k;
    cin >> n;
    int arr[1000];
    for(int i = 0; i < n; i++) cin >> arr[i];
    cin >> k;

    for(int i = 0; i < n; i += k) {
        int start = i, end = min(i + k - 1, n - 1);
        while(start < end) {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
            start++;
            end--;
        }
    }

    for(int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;

    return 0;
}