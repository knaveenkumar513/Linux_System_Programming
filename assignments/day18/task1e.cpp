#include <iostream>
using namespace std;

// Modify value using double pointer
void modifyValue(int **pp) {
    **pp = **pp + 10;
}

// Change pointer to another variable
void changePointer(int **pp, int *newAddr) {
    *pp = newAddr;
}

// Modify array using double pointer
void modifyArray(int **pp, int n) {
    for (int i = 0; i < n; i++) {
        *(*pp + i) = *(*pp + i) * 2;
    }
}

int main() {
    int x = 5;
    int y = 20;

    int *p = &x;
    int **pp = &p;

    cout << "Initial values:\n";
    cout << "x = " << x << endl;
    cout << "y = " << y << endl;

    // Modify value using double pointer
    modifyValue(pp);
    cout << "\nAfter modifyValue:\n";
    cout << "x = " << x << endl;

    // Change pointer to point to y
    changePointer(pp, &y);
    cout << "\nAfter changePointer:\n";
    cout << "Now p points to y\n";
    cout << "**pp = " << **pp << endl;

    // Array example
    int arr[5] = {1, 2, 3, 4, 5};
    int *ptr = arr;
    int **pptr = &ptr;

    modifyArray(pptr, 5);

    cout << "\nArray after modification:\n";
    for (int i = 0; i < 5; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}