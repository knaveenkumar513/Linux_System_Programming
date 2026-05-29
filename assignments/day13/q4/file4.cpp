#include <iostream>
#include <cstring>
using namespace std;

int main() {
    char str1[100], str2[100];
    cin.getline(str1, 100);
    cin.getline(str2, 100);

    int len2 = strlen(str2);
    char result[100];
    int idx = 0;

    for(int i = 0; i < len2; i++) {
        bool found = false;
        for(int j = 0; str1[j] != '\0'; j++) {
            if(str2[i] == str1[j]) {
                found = true;
                break;
            }
        }
        if(!found) result[idx++] = str2[i];
    }
    result[idx] = '\0';
    cout << result << endl;
    return 0;
}