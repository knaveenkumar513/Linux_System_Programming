#include<iostream>
using namespace std;
int main(){
    int rows;
    cout<<"Enter number of rows: "<<endl;
    cin>>rows;
    int columns;
    cin>>columns;
    cout<<"Enter number of columns: "<<endl;
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            cout<<"*";
        }
        cout<<endl;
    }

    return 0;
}