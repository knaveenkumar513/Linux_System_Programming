#include <iostream>
using namespace std;

// Global variables
int globalVar = 100;
static int staticGlobal = 200;
const int globalConst = 300;

int main() {

    // Local variables
    int localVar = 10;
    static int staticLocal = 20;
    const int localConst = 30;

    // Heap allocation
    int *heapVar = new int(50);

    cout << "Program running...\n"; // breakpoint here

    delete heapVar;
    return 0;
}