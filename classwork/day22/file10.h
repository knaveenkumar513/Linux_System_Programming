#include<iostream>
#include<cstring>
#include<string>
#define SIZE 5
using namespace std;
template<typename T>
class Stack{
    public:
    Stack();
    void push(T);
    T pop();
    T topElement();
    bool isFull();
    bool isEmpty();
    void displayStack();

private:
int top;
T st[SIZE];

};