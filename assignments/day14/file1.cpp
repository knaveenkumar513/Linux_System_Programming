#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;

    int arr[1000];

    for(int i = 0; i < n; i++)
        cin >> arr[i];

    int max = arr[0];
    for(int i = 1; i < n; i++)
        if(arr[i] > max)
            max = arr[i];

    int second = arr[0];
    for(int i = 0; i < n; i++)
        if(arr[i] != max && arr[i] > second)
            second = arr[i];

    cout << second;

    return 0;
}