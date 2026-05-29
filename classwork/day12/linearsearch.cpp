#include<iostream>
#define SIZE 10
using namespace std;

int main(){
    int arr[SIZE];

    cout << "Enter the " << SIZE << " elements of array" << endl;
    for(int i = 0; i < SIZE; i++){
        cout << "Enter array element: ";
        cin >> arr[i];
    }

    for(int i = 0; i < SIZE; i++){
        cout << "Value at index " << i << " is " << arr[i] << endl;
    }

    int key;
    cout << "Enter the value to be searched" << endl;
    cin >> key;

    int i;
    for(i = 0; i < SIZE; i++){
        if(key == arr[i]){
            break;
        }
    }

    if(i > SIZE-1){
        cout << "Element not found" << endl;
    }
    else{
        cout << "Element found at index " << i << endl;
    }

    return 0;
}