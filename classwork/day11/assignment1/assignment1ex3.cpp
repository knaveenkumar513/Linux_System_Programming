#include<iostream>
using namespace std;
int main(){
    int n;
    int fact=1;
    cout<<"Enter a number :"<<endl;
    cin>>n;
    for(int i=1;i<=n;i++){
        fact=fact*i;
    }
    cout<<"The factorial of number "<<n<<" is "<<fact<<endl;
    return 0;
}