/*

Operator Overloading

obj3 = obj1 + obj2

*/

#include <iostream>

using namespace std;

class Rectangle
{
    int w;
    int h;
public:
    Rectangle(int v1, int v2): w(v1),h(v2){}
    int calcArea() { return w*h; }
    Rectangle operator+(const Rectangle &objR2)
    {
        return Rectangle((this->w + objR2.w),(this->h + objR2.h));
    }


};

int main()
{
    Rectangle r1(3,4);
    Rectangle r2(4,5);

    Rectangle r3 = r1+r2;

    cout<<"Area of r3: "<<r3.calcArea()<<endl;

    

    return 0;
}