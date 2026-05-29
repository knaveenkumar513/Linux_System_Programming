#include<iostream>
using namespace std;

// First namespace
namespace First {
    void show() {
        cout << "This is First namespace function" << endl;
    }
}

// Second namespace
namespace Second {
    void show() {
        cout << "This is Second namespace function" << endl;
    }
}

int main() {

 
    First::show();
    Second::show();

    return 0;
}