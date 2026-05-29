#include<iostream>
#define PI 3.14159
using namespace std;
int main(){
    float radius,area;
    cout<<"Enter Radius of the Circle: "<<endl;
    cin>>radius;
    area=PI*radius*radius;
    cout<<"The Area of the Circle is : "<<area<<endl;
    return 0;
}