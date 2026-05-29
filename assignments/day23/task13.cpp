#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // Unsorted names
    vector<string> names = {"John", "Alice", "Bob", "David", "Charlie"};

    // Sort in descending order using lambda
    sort(names.begin(), names.end(), [](string a, string b) {
        return a > b;   // descending
    });

    // Print sorted names
    cout << "Sorted names (descending):\n";
    for (string name : names) {
        cout << name << " ";
    }

    return 0;
}