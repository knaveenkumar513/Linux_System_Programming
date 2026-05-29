#include<iostream>
using namespace std;
int main(){
    int n;
    cout<<"Enter the factorial number: "<<endl;
    cin>>n;
    int product=1;
    for(int i=1;i<=n;i++){
        product=product*i;
    }
    cout<<"The factorial of "<<"n is "<<product;
    return 0;
}