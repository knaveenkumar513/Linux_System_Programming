#include <iostream>
using namespace std;

// Normal structure (with padding)
struct Normal {
    char c;
    int i;
    short s;
};

// Packed structure (no padding)
#pragma pack(1)
struct Packed {
    char c;
    int i;
    short s;
};
#pragma pack()  // reset

int main() {
    Normal n = {'A', 100, 10};
    Packed p = {'B', 200, 20};

    cout << "Program running...\n"; // breakpoint here
    return 0;
}