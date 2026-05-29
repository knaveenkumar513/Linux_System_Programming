#include <iostream>
using namespace std;

class Person {
private:
    int salary;

protected:
    int age;

public:
    string name;

    void setData() {
        name = "Ravi";
        age = 25;
        salary = 50000;
    }

    void showData() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Salary: " << salary << endl;
    }
};

class Employee : public Person {
public:
    void accessProtected() {
        cout << "Accessing age from child class: " << age << endl;
    }
};

int main() {
    Person p;
    p.setData();

    cout << "Public access:\n";
    cout << p.name << endl;

    p.showData();

    Employee e;
    e.setData();
    e.accessProtected();

    return 0;
}