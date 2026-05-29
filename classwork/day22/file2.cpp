#include<iostream>
using namespace std;
namespace mns{

    int val=100;
    void display(){
        cout<<"\n Inside my name space "<<endl;
    }
}
int main(){

    cout<<"\nValue: "<<mns::val<<endl;
    mns::display();
    return 0;
}