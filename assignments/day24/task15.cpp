#include <iostream>
#include <typeinfo>
#include <string>
using namespace std;

int main() {
    // auto variables
    auto a = 10;          // int
    auto b = 5.5;         // double
    auto c = 'A';         // char
    auto d = "Hello";     // const char*
    auto e = string("Hi"); // string

    // Print values
    cout << "Values:\n";
    cout << a << " " << b << " " << c << " " << d << " " << e << endl;

    // Print types
    cout << "\nTypes:\n";
    cout << "a: " << typeid(a).name() << endl;
    cout << "b: " << typeid(b).name() << endl;
    cout << "c: " << typeid(c).name() << endl;
    cout << "d: " << typeid(d).name() << endl;
    cout << "e: " << typeid(e).name() << endl;

    return 0;
}