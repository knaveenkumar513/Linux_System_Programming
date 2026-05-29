#include <iostream>
using namespace std;

void removeDuplicates(string &s) {
    int n = s.length();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; ) {
            if (s[i] == s[j]) {
                s.erase(j, 1);
                n--;
            } else {
                j++;
            }
        }
    }
}

int main() {
    string s = "programming";
    removeDuplicates(s);
    cout << s;
    return 0;
}