#include<iostream>
using namespace std;
class Base{
    public:
    int x=10;
    protected:
    int y=20;
    private:
    int z=30;
};
class Derived: public Base{
    public:
    void show(){
        cout<<x<<endl;
        cout<<y<<endl;
        cout<<z<<endl;
    }
};
int main(){
  Derived d;
  cout<<d.x<<end;
  d.show();
}