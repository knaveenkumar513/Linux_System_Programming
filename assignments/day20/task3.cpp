#include <iostream>
using namespace std;

class Point
{
private:
    int x, y;

public:
    // Constructor
    Point(int x = 0, int y = 0)
    {
        this->x = x;
        this->y = y;
    }

    // Overloading + operator
    Point operator+(const Point &p)
    {
        Point temp;
        temp.x = this->x + p.x;
        temp.y = this->y + p.y;
        return temp;
    }

    // Display function
    void display()
    {
        cout << "(" << x << ", " << y << ")" << endl;
    }
};

int main()
{
    Point p1(2, 3);
    Point p2(4, 5);

    Point p3 = p1 + p2;   // calls overloaded operator

    cout << "Point 1: ";
    p1.display();

    cout << "Point 2: ";
    p2.display();

    cout << "Result (p1 + p2): ";
    p3.display();

    return 0;
}