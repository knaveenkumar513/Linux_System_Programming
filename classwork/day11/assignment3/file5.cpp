#include<iostream>
using namespace std;
int main(){

    float m1,m2,m3,m4,m5;
    float total,total_percentage;
    cout<<"Enter all the marks: "<<endl;
    cin>>m1>>m2>>m3>>m4>>m5;
    if(m1<0||m1>100||m2<0||m2>100||m3<0||m3>100||m4<0||m4>100||m5<0||m5>100){
    cout<<"Invalid Input"<<endl;    
    }
    else{
    total=m1+m2+m3+m4+m5;
    total_percentage=(total/5);
    cout<<"The Total Marks and Percentage is  "<<total<<" "<<total_percentage<<endl;
    }
    return 0;
}