#include <iostream>
#include <memory>

using namespace std;

class Rectangle
{
private:
    int l,b;
public:
    Rectangle(int l, int b){
        this->l = l;
        this->b = b;
    }
    int area() { return l*b; }
};

int main()
{
    shared_ptr<Rectangle> ptr1(new Rectangle(3,5));
   
    weak_ptr<Rectangle> ptr2(ptr1);
    cout<<ptr1->area()<<endl;
    
    cout<<ptr1.use_count()<<endl;
    cout<<(*ptr2.lock()).area()<<endl;
    auto temp=ptr2.lock();
    cout<<"Area: "<<temp->area()<<endl;
    cout<<"count: "<<ptr2.use_count()<<endl;

    return 0;
}