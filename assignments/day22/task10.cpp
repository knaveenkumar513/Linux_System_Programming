#include <iostream>
#include <string>
using namespace std;

// Template function
template <typename T>
T compare(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    // int
    int i1 = 10, i2 = 20;
    cout << "Larger int: " << compare(i1, i2) << endl;

    // float
    float f1 = 5.5, f2 = 2.3;
    cout << "Larger float: " << compare(f1, f2) << endl;

    // string
    string s1 = "apple", s2 = "banana";
    cout << "Larger string: " << compare(s1, s2) << endl;

    return 0;
}