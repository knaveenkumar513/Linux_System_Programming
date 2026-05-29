#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n, count = 0;
        cin >> n;

        for (int a = 1; a <= n; a++) {
            for (int b = a; b <= n; b++) {
                for (int c = b; c <= n; c++) {
                    int d = n - (a + b + c);
                    if (d >= c) count++;
                }
            }
        }

        cout << count << endl;
    }

    return 0;
}