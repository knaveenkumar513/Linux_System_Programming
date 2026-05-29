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
        : Employee(n, a, id)
    {
        teamSize = tsize;
    }

    void dispManager()
    {
        disEmp();
        cout << "Team Size: " << teamSize << endl;
    }
};

class Department
{
protected:
    string deptName;

public:
    Department(string d = "General") : deptName(d) {}

    void dispDep()
    {
        cout << "Dept: " << deptName << endl;
    }
};

// Multiple Inheritance
class TechLead : public Employee, public Department
{
public:
    TechLead(string n, int a, int id, string dept)
        : Employee(n, a, id), Department()
    {
    }

    void dispTechLead()
    {
        disEmp();
        dispDep();
    }
};
class Developer: public Person{
    public:
    Developer(string n,int a):Person(n,a){}
    void role(){
        cout<<name<<"is a developer"<<endl;
    }
};
class Tester: public Person{
    public:
    Tester(string n,int a):Person(n,a){}
    void role(){
        cout<<name<<"is a Tester"<<endl;
    }
};
int main()
{
    Developer d("Naveen ",24);
    Tester t("amose ",25);
    d.role();
    t.role();
  

    return 0;
}