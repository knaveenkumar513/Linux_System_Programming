/*
polymorphism
*/
#include<iostream>
using namespace std;


int addition(int , int );
float addition(float,float);

int main()
{
    cout<<addition(10,20)<<endl;
    cout<<addition(10.5f,11.9f)<<endl;
    return 0;
}

int addition(int v1,int v2){
    cout<<"addition of 2 ints "<<endl;
    return v1+v2;
}
float addition(float v1,float v2){
    cout<<"addition of 2 floats "<<endl;
    return v1+v2;
}