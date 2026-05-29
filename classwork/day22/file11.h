/*
class templates

template <typename T>
class className
{
    private:
        T v1;
    public:
        T func(T v2);
};



template <typename T1, typename T2>
class className
{
    private:
        T1 v1;
        T2 v2;
    public:
        T2 func(T1, T2);
};
generic class

*/

#pragma once
#include <iostream>
#include <cstring>
#include <string>

#define SIZE 5


using namespace std;


template <typename T>
class Stack
{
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




template <typename T> 
Stack<T>::Stack() { top = -1; }

template <typename T>
void Stack<T>::push(T val)
{
    if(isFull()){
        cout<<"\nStack is Full"<<endl;
        return;
    }
    top++;
    st[top]=val;
}

template <typename T>
T Stack<T>::pop()
{
    if(isEmpty())
    {
        cout<<"\nStack is Empty"<<endl;
    }
    T popped_ele = st[top];

    top--;
    return popped_ele;
}

template <typename T>
bool Stack<T>::isEmpty()
{
    if(top == -1)
        return 1;
    else
        return 0;
}

template <typename T>
bool Stack<T>::isFull()
{
    if(top == (SIZE -1))
        return 1;
    else
        return 0;
}


template <typename T>
T Stack<T>::topElement()
{
    return st[top];
}

template <typename T>
void Stack<T>::displayStack()
{
    if(isEmpty())
    {
        cout<<"\nStack is Empty"<<endl;
        return;
    }
    cout<<"\nStack is"<<endl;
    for(int i=top;i>=0;i--)
        cout<<st[i]<<endl;
    cout<<endl;
}

