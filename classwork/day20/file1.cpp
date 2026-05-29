#include <iostream>
using namespace std;

class A
{
private:
    int a, b;

public:
    // Default constructor
    A()
    {
        cout << "Default constructor called\n";
        a = 0;
        b = 0;
    }

    // Parameterized constructor
    A(int a, int b)
    {
        cout << "Parameterized constructor called\n";
        this->a = a;
        this->b = b;
    }

    // Setter for A
    void setA(int a)
    {
        this->a = a;
    }

    // Getter for A
    int getA()
    {
        return a;
    }

    // Setter for B
    void setB(int b)
    {
        this->b = b;
    }

    // Getter for B
    int getB()
    {
        return b;
    }

    // Display function
    void dispA()
    {
        cout << "a = " << a << " b = " << b << endl;
    }
};

int main()
{
    A obj(10, 20);

    obj.dispA();

    obj.setA(50);
    obj.setB(100);

    obj.dispA();

    return 0;
}