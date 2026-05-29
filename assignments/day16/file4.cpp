#include <iostream>
#include <stack>
#include <string>
using namespace std;

int precedence(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}

string infixToPostfix(string s) {
    stack<char> st;
    string result = "";

    for (int i = 0; i < s.length(); i++) {
        if (isdigit(s[i])) {
            result += s[i];
        }
        else if (s[i] == '(') {
            st.push(s[i]);
        }
        else if (s[i] == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }
            st.pop();
        }
        else {
            while (!st.empty() && precedence(st.top()) >= precedence(s[i])) {
                result += st.top();
                st.pop();
            }
            st.push(s[i]);
        }
    }

    while (!st.empty()) {
        result += st.top();
        st.pop();
    }

    return result;
}

int evaluatePostfix(string s) {
    stack<int> st;

    for (int i = 0; i < s.length(); i++) {
        if (isdigit(s[i])) {
            st.push(s[i] - '0');
        }
        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            if (s[i] == '+') st.push(a + b);
            else if (s[i] == '-') st.push(a - b);
            else if (s[i] == '*') st.push(a * b);
            else if (s[i] == '/') st.push(a / b);
        }
    }

    return st.top();
}

int main() {
    string infix;
    cin >> infix;

    string postfix = infixToPostfix(infix);
    cout << postfix << endl;

    cout << evaluatePostfix(postfix);

    return 0;
}