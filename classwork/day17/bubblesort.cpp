#include<iostream>
using namespace std;
int main(){

    int arr[5]={3,1,6,9,4};
    int length=sizeof(arr)/sizeof(arr[0]);
    for(int i=0;i<length-1;i++){
        for(int j=0;j<length-i-1;j++){
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                 arr[j+1]=temp;
                
               
            }
        }
    }
    for(int k=0;k<length;k++){
        cout<<arr[k]<<" ";
    }

}