#include <iostream>
using namespace std;

class Person
{
protected:
    string name;
    int age;

public:
    Person(string name = "Unknown", int age = 0)
    {
        this->name = name;
        this->age = age;
    }

    void disPerson()   // ✅ Added this function
    {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }
};

class Employee : public Person   // ✅ fixed here
{
protected:
    int empid;

public:
    Employee(string n, int a, int id)
        : Person(n, a)
    {
        empid = id;
    }

    void disEmp()
    {
        disPerson();  // ✅ now works
        cout << "Id: " << empid << endl;
    }
};

int main()
{
    Employee e("naveen", 24, 101);
    e.disEmp();

    return 0;
}