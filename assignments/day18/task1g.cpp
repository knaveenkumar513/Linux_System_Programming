#include <iostream>
using namespace std;

// Arithmetic functions
int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b == 0) {
        cout << "Division by zero not allowed\n";
        return 0;
    }
    return a / b;
}

// Function that takes function pointer
int operation(int (*func)(int, int), int x, int y) {
    return func(x, y);
}

int main() {
    int choice, a, b;

    cout << "Enter two numbers: ";
    cin >> a >> b;

    cout << "\n1. Add\n2. Subtract\n3. Multiply\n4. Divide\n";
    cout << "Enter choice: ";
    cin >> choice;

    int result;

    switch(choice) {
        case 1:
            result = operation(add, a, b);
            break;
        case 2:
            result = operation(subtract, a, b);
            break;
        case 3:
            result = operation(multiply, a, b);
            break;
        case 4:
            result = operation(divide, a, b);
            break;
        default:
            cout << "Invalid choice\n";
            return 0;
    }

    cout << "Result = " << result << endl;

    return 0;
}