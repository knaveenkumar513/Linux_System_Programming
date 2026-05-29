/*
polymorphism
*/
#include<iostream>
using namespace std;


class Calculator{
    public:
    int addition(int v1,int v2){
        return v1+v2;
    }
      
    
    float addition(float v1,float v2){
        return v1+v2;
    }
};
int main(){
    Calculator obj;
    cout<<obj.addition(10,20)<<endl;
    cout<<obj.addition(2.9f,1.4f)<<endl;
    return 0;
}
