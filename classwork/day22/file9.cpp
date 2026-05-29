#include<iostream>
using namespace std;

template<typename T1,typename T2>
T2 addition(T1 v1,T2 v2){
    T2 result=v1+v2;
    return result;
}
template<class T>
T findMax(T v1, T v2){
    return ((v1>v2)?v1:v2);
}
int main(){
    int a=10,b=20;
    float x=30.3f,y=44.4f;
    cout<<addition(a,x)<<endl;
    cout<<addition(x,y)<<endl;
    string fname="naveen",sname="kumar";
     cout<<addition(fname,sname)<<endl;
      cout<<addition('A',32)<<endl;

    cout<<findMax(1,2)<<endl;
    cout<<findMax(2.3,4.3)<<endl;
    cout<<findMax('A','b')<<endl;
    return 0;
}