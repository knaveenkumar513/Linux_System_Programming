#include <iostream>
#include <stack>
using namespace std;

int main() {
    stack<int> s1, s2;
    int choice, x;

    while (true) {
        cout << "\n1.Enqueue  2.Dequeue  3.Front  4.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> x;
                s1.push(x);
                break;

            case 2:
                if (s1.empty() && s2.empty()) {
                    cout << "Queue is empty\n";
                } else {
                    if (s2.empty()) {
                        while (!s1.empty()) {
                            s2.push(s1.top());
                            s1.pop();
                        }
                    }
                    cout << "Deleted: " << s2.top() << endl;
                    s2.pop();
                }
                break;

            case 3:
                if (s1.empty() && s2.empty()) {
                    cout << "Queue is empty\n";
                } else {
                    if (s2.empty()) {
                        while (!s1.empty()) {
                            s2.push(s1.top());
                            s1.pop();
                        }
                    }
                    cout << "Front: " << s2.top() << endl;
                }
                break;

            case 4:
                return 0;

            default:
                cout << "Invalid choice\n";
        }
    }
}