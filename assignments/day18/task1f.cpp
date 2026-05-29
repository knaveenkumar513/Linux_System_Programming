#include <iostream>
using namespace std;

void func2(int x, int y) {
    int a = x + y;
    int b = x * y;

    cout << "Inside func2\n";
    cout << "Address of x: " << &x << endl;
    cout << "Address of y: " << &y << endl;
    cout << "Address of a: " << &a << endl;
    cout << "Address of b: " << &b << endl;
}

void func1(int p) {
    int m = p + 5;

    cout << "Inside func1\n";
    cout << "Address of p: " << &p << endl;
    cout << "Address of m: " << &m << endl;

    func2(m, p);
}

int main() {
    int val = 10;

    cout << "Inside main\n";
    cout << "Address of val: " << &val << endl;

    func1(val);

    return 0;
}