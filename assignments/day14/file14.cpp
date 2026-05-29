#include <iostream>
using namespace std;

void add() {
    int a, b;
    cin >> a >> b;
    cout << a + b << endl;
}

void subtract() {
    int a, b;
    cin >> a >> b;
    cout << a - b << endl;
}

void multiply() {
    int a, b;
    cin >> a >> b;
    cout << a * b << endl;
}

void divide() {
    int a, b;
    cin >> a >> b;
    if (b != 0)
        cout << a / b << endl;
    else
        cout << "Error" << endl;
}

int main() {
    void (*menu[])() = {add, subtract, multiply, divide};
    int choice;

    do {
        cout << "1.Add 2.Subtract 3.Multiply 4.Divide 0.Exit\n";
        cin >> choice;

        if (choice >= 1 && choice <= 4)
            menu[choice - 1]();
    } while (choice != 0);

    return 0;
}