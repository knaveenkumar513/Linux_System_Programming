#include <iostream>
#include <vector>
using namespace std;

int main() {
    // Create and initialize vector
    vector<int> numbers = {1, 2, 3, 4, 5};

    // Range-based loop
    cout << "Elements are:\n";
    for (int num : numbers) {
        cout << num << " ";
    }

    return 0;
}