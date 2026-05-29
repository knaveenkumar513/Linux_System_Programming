#include<iostream>
using namespace std;
int main(){
    int rows,columns;
    int count=1;
    cout<<"Enter number of rows: "<<endl;
    cin>>rows;
    cout<<"Enter number of columns: "<<endl;
    cin>>columns;
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            cout<<count++<<" ";
        }
        cout<<endl;
    }

    return 0;
}