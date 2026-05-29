#include <iostream>
using namespace std;

// Logging macro
#define LOG(msg) \
    cout << "[LOG] " << msg \
         << " | Function: " << __FUNCTION__ \
         << " | Line: " << __LINE__ << endl;

void testFunction() {
    LOG("Inside testFunction");
}

int main() {

    // Using predefined macros
    cout << "File Name: " << __FILE__ << endl;
    cout << "Date: " << __DATE__ << endl;
    cout << "Time: " << __TIME__ << endl;
    cout << "Function: " << __FUNCTION__ << endl;
    cout << "Line: " << __LINE__ << endl;

    LOG("Program started");

    testFunction();

    LOG("Program ended");

    return 0;
}