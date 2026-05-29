#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string arr[] = {"naveen", "kumar", "karri"};
    int n = sizeof(arr) / sizeof(arr[0]);

    sort(arr, arr + n);  

    for (string s : arr)
        cout << s << " ";

    return 0;
}