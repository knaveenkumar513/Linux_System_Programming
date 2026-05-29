#include<iostream>
#include "file10.h"
template <typename T>
Stack<T>::Stack(){top=-1;}
template <typename T>
void Stack<T>::push(T val){
    if(idFull()){
        cout<<"\nStack is Full"<<endl;
        return;
    }
    top++;
    st[top]=val;
}
template <typename T>
T Stack<T>::pop()
{
    if(isEMpty()){
        cout<<"\nStack is empty"<<endl;
    }
    T popped_ele=st[top];
    
    top--;
    return popped_ele;
}
template<typename T>
bool Stack<T>::isEMpty(){
    if(top==-1)
        return 1;
    
    else
        return 0;
    

}
template<typename T>
bool Stack<T>::isFull(){
    if(top==(SIZE-1))
        return 1;
    
    else
        return 0;
}
template<typename T>
T Stack<T>::topElement(){
    return st[top];
}
template<typename T>
void Stack<T>::displayStack(){
    if(isEmpty()){
        cout<<"\n Stack is Empty"<<endl;
        return;
    }
    cout<<"\nStack is"<<endl;
    for(int i=top;i>0;i--)
    cout<<st
}