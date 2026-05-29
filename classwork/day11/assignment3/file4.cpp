#include<iostream>
using namespace std;
int main(){
    int swap1,swap2;
    cout<<"Enter the first number : "<<endl;
    cin>>swap1;
    cout<<"Enter the second number : "<<endl;
    cin>>swap2;
    cout<<"Entered numbers are "<<swap1<<" and "<<swap2<<endl;
    swap1=swap1+swap2;
    swap2=swap1-swap2;
    swap1=swap1-swap2;
    cout<<"The swapped numbers are "<<swap1<<" and "<<swap2<<endl;
    return 0;
}