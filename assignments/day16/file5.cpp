#include <iostream>
#include <stack>
using namespace std;

int main() {
    int n;

    cout << "Enter number of days: ";
    cin >> n;

    int price[n], span[n];

    cout << "Enter stock prices:\n";
    for (int i = 0; i < n; i++) {
        cin >> price[i];
    }

    stack<int> s; // stores indices

    // First day
    span[0] = 1;
    s.push(0);

    // Process remaining days
    for (int i = 1; i < n; i++) {

        // Remove smaller or equal prices
        while (!s.empty() && price[s.top()] <= price[i]) {
            s.pop();
        }

        // Calculate span
        if (s.empty()) {
            span[i] = i + 1;
        } else {
            span[i] = i - s.top();
        }

        s.push(i);
    }

    // Output result
    cout << "Stock Span:\n";
    for (int i = 0; i < n; i++) {
        cout << span[i] << " ";
    }

    return 0;
}