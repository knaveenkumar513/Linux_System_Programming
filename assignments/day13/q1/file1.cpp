#include <iostream>
#include <string>
using namespace std;

int find_pos(const string& input, const string& word) {
    for (int i = 0; i <= input.length() - word.length(); i++) {
        int j;
        for (j = 0; j < word.length(); j++) {
            if (input[i + j] != word[j]) break;
        }
        if (j == word.length()) return i;
    }
    return -1;
}

int main() {
    string input;
    getline(cin, input);

    int pos_are = find_pos(input, "are");
    int pos_i = find_pos(input, "i");

    int sum = pos_are + pos_i;

    cout << "Sum = " << sum << endl;

    return 0;
}