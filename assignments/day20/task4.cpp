#include <iostream>
using namespace std;

// Base class
class Shape
{
public:
    // Virtual function
    virtual void draw()
    {
        cout << "Drawing a generic shape" << endl;
    }
};

// Derived class: Circle
class Circle : public Shape
{
public:
    void draw()
    {
        cout << "Drawing a Circle" << endl;
    }
};

// Derived class: Square
class Square : public Shape
{
public:
    void draw()
    {
        cout << "Drawing a Square" << endl;
    }
};

int main()
{
    Shape* s;   // base class pointer

    Circle c;
    Square sq;

    s = &c;
    s->draw();   // calls Circle's draw()

    s = &sq;
    s->draw();   // calls Square's draw()

    return 0;
}