#include<iostream>
using namespace std;

int main(){
    int n;
    cout << "Enter size of array: " << endl;
    cin >> n;

    int arr[n];

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int *start = arr;
    int *end = arr + n - 1;

    while(start < end){
        int temp = *start;
        *start = *end;
        *end = temp;

        start++;
        end--;
    }

    // print reversed array
    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}