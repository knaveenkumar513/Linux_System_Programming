#include <iostream>
#include <vector>
using namespace std;

// Function to find sum
int findSum(const vector<int>& v) {
    int sum = 0;
    for (int num : v) {
        sum += num;
    }
    return sum;
}

// Function to find average
float findAverage(const vector<int>& v) {
    int sum = findSum(v);
    return (float)sum / v.size();
}

int main() {
    // Create and populate vector
    vector<int> numbers = {10, 20, 30, 40, 50};

    // Calculate sum and average
    int sum = findSum(numbers);
    float avg = findAverage(numbers);

    // Output
    cout << "Sum: " << sum << endl;
    cout << "Average: " << avg << endl;

    return 0;
}