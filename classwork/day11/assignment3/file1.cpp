#include<iostream>
using namespace std;
int main(){
    float salary,gross;
    cout<<"Enter Basic Salary: "<<endl;
    cin>>salary;
    gross=((salary)*40/100)+((salary)*20/100)+salary;
    cout<<"THe gross salary is:"<<gross<<endl;

    return 0;
}