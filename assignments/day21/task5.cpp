#include <iostream>
using namespace std;

// Abstract base class
class Shape
{
public:
    // Pure virtual function
    virtual void draw() = 0;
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
    s->draw();

    s = &sq;
    s->draw();

    return 0;
}