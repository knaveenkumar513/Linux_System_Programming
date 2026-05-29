#include <iostream>
using namespace std;

int findMax(int *ptr, int n) {
    int max = *ptr;  // assume first element is max

    for(int i = 1; i < n; i++) {
        if(*(ptr + i) > max) {
            max = *(ptr + i);
        }
    }

    return max;
}

int main() {
    int n;

    cout << "Enter size: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements: ";
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int result = findMax(arr, n);

    cout << "Maximum element is: " << result;

    return 0;
}