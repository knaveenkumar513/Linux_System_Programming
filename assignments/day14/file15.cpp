#include <iostream>
using namespace std;

bool ascending(int a, int b) {
    return a > b;
}

bool descending(int a, int b) {
    return a < b;
}

void sortArray(int arr[], int n, bool (*compare)(int, int)) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (compare(arr[j], arr[j + 1])) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arr[] = {5, 2, 9, 1, 3};
    int n = sizeof(arr) / sizeof(arr[0]);
    int choice;

    cin >> choice;

    if (choice == 1)
        sortArray(arr, n, ascending);
    else
        sortArray(arr, n, descending);

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}