#include <iostream>
#include <cstring>
using namespace std;

int main() {
    char str1[50], str2[50];
    cin >> str1 >> str2;

    int len1 = strlen(str1), len2 = strlen(str2);
    int i = 0, j = 0;
    while(i < len1 || j < len2) {
        if(j < len2) cout << str2[j++];
        if(i < len1) cout << str1[i++];
    }
    cout << endl;
    return 0;
}