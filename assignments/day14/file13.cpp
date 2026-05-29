#include <iostream>
using namespace std;

int add(int a,int b){ return a+b; }
int sub(int a,int b){ return a-b; }
int mul(int a,int b){ return a*b; }
int divide(int a,int b){ return a/b; }

int main() {
    int a, b, ch;
    cout << "Enter two numbers: ";
    cin >> a >> b;

    cout << "1.+  2.-  3.*  4./ : ";
    cin >> ch;

    int (*op)(int,int);  // function pointer

    if(ch==1) op = add;
    else if(ch==2) op = sub;
    else if(ch==3) op = mul;
    else op = divide;

    cout << "Result = " << op(a,b);
}