#include <iostream>
using namespace std;

// Count set bits (fast - Brian Kernighan’s Algorithm)
int countSetBits(int n) {
    int count = 0;
    while (n) {
        n = n & (n - 1);
        count++;
    }
    return count;
}

// Get i-th bit
int getBit(int n, int i) {
    return (n >> i) & 1;
}

// Set i-th bit
int setBit(int n, int i) {
    return n | (1 << i);
}

// Toggle i-th bit
int toggleBit(int n, int i) {
    return n ^ (1 << i);
}

int main() {
    int n, choice, i;

    cout << "Enter number: ";
    cin >> n;

    do {
        cout << "\n1.Count Set Bits\n2.Get Bit\n3.Set Bit\n4.Toggle Bit\n5.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Set bits = " << countSetBits(n) << endl;
                break;

            case 2:
                cout << "Enter position: ";
                cin >> i;
                cout << "Bit = " << getBit(n, i) << endl;
                break;

            case 3:
                cout << "Enter position: ";
                cin >> i;
                n = setBit(n, i);
                cout << "Result = " << n << endl;
                break;

            case 4:
                cout << "Enter position: ";
                cin >> i;
                n = toggleBit(n, i);
                cout << "Result = " << n << endl;
                break;

        }
    } while(choice != 5);

    return 0;
}