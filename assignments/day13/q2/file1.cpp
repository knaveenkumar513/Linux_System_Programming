#include<iostream>
using namespace std;
int main(){
    int n;
    cout<<"Enter number of elements we has to print sequence: "<<endl;
    cin>>n;
    for(int i=1;i<n;i++){
        cout<<i*i-1<<" ";
    }
    return 0;
}