#include <iostream>
#define MAX 5
using namespace std;
void readList(int arr[]) {
    cout << "Enter elements:" << endl;
    for(int i = 0; i < MAX; i++) {
        cin >> arr[i];
    }
}
void printList(int arr[]) {
    for(int i = 0; i < MAX; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
void sortListDesc(int arr[]) {
    for(int i = 0; i < MAX - 1; i++) {
        for(int j = i + 1; j < MAX; j++) {
            if(arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}
int main() {
    int arr[MAX];
    readList(arr);
    cout << "Original list: ";
    printList(arr);
    sortListDesc(arr);
    cout << "Sorted list (Descending): ";
    printList(arr);
    return 0;
}