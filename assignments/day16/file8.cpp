#include<iostream>
using namespace std;
void printBinary(int num){
    int binary[32];
    int i=0;
    if(num==0){
        cout<<0;
        return;
    }
    while(num>0){
        binary[i++]=num%2;
        num/=2;
    }
    for(int j=i-1;j>=0;j--){
        cout<<binary[j];
    }
   
}
int main(){
     int n;
    cout<<"Enter N: ";
    cin>>n;
    for(int i=1;i<=n;i++){
        printBinary(i);
        cout<< " ";
    }
    return 0;
}