#include <iostream>
using namespace std;

bool areAnagram(string s1, string s2) {
    if (s1.length() != s2.length())
        return false;

    for (int i = 0; i < s1.length(); i++) {
        int count1 = 0, count2 = 0;

        for (int j = 0; j < s1.length(); j++) {
            if (s1[i] == s1[j]) count1++;
            if (s1[i] == s2[j]) count2++;
        }

        if (count1 != count2)
            return false;
    }

    return true;
}

int main() {
    string s1 = "listen";
    string s2 = "silent";

    if (areAnagram(s1, s2))
        cout << "Anagram";
    else
        cout << "Not Anagram";

    return 0;
}