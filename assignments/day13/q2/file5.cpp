#include<iostream>
using namespace std;
int main(){
    int rows,columns;
    cout<<"Enter number of rows: "<<endl;
    cin>>rows;
    cout<<"Enter number of columns: "<<endl;
    cin>>columns;
    for(int i=0;i<rows;i++){
        for(int j=0;j<=i;j++){
            cout<<"*"<<" ";
        }
        cout<<endl;
    }
    for(int i=1;i<rows;i++){
        for(int j=0;j<rows-i;j++){
            cout<<"*"<<" ";
        }
        cout<<endl;
    }
    
}