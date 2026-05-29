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

    void disPerson()
    {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }
};

class Employee : public Person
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
        disPerson();
        cout << "Id: " << empid << endl;
    }
};

// Multilevel Inheritance
class Manager : public Employee
{
    int teamSize;

public:
    Manager(string n, int a, int id, int tsize)
        : Employee(n, a, id)   // ✅ fixed
    {
        teamSize = tsize;
    }

    void dispManager()
    {
        disEmp();  // shows Person + Employee data
        cout << "Team Size: " << teamSize << endl;
    }
};

int main()
{
    Manager m("Naveen", 24, 101, 10);
    m.dispManager();   // better to call this

    return 0;
}