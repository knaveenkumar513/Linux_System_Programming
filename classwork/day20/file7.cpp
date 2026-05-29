/*
function overide
*/
#include <iostream>

using namespace std;
//abstract base class
class Animal
{
    public:
    virtual ~Animal(){}
    virtual void sound()=0;
    virtual void move()=0;
};
class Dog:public Animal
{
    public:
    void sound(){cout<<"\nDog Barks"<<endl;}
    void move(){cout<<"\nDog can walk,and jump"<<endl;}
    void hunt(){cout<<"\nDog can hunt"<<endl;}
};
int main(){
    
    
   /* Dog d;
    d.hunt();
    d.move();
    d.sound();*/
    Animal *bcptr=new Dog;
    bcptr->move();
    bcptr->sound();
   // bcptr->hunt();
    
    
    
    return 0;
}