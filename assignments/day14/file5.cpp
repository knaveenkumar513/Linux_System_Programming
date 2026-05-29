#include <iostream>
using namespace std;

void swap(int *a, int *b) {
    *a = *a + *b;
    *b = *a - *b;
    *a = *a - *b;
}

int main() {
    int x, y;

    cout << "Enter two numbers: ";
    cin >> x >> y;

    swap(&x, &y);

    cout << "After swap: " << x << " " << y;

    return 0;
}