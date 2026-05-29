#include <iostream>
using namespace std;

// Function to divide two numbers
int divide(int a, int b)
{
    if (b == 0)
        throw "Division by zero error";  // throw exception

    return a / b;
}

int main()
{
    int x = 10, y = 0;

    try
    {
        int result = divide(x, y);
        cout << "Result = " << result << endl;
    }
    catch (const char* msg)
    {
        cout << "Exception: " << msg << endl;
    }

    return 0;
}