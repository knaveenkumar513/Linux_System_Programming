#include <iostream>
using namespace std;

int square(int x) {
    return x * x;
}

int increment(int x) {
    return x + 1;
}

void apply(int arr[], int n, int (*func)(int)) {
    for (int i = 0; i < n; i++) {
        arr[i] = func(arr[i]);
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    int choice;

    cin >> choice;

    if (choice == 1)
        apply(arr, n, square);
    else
        apply(arr, n, increment);

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}