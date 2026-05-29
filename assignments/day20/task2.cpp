// task2.cpp
#include <iostream>
using namespace std;

class Car
{
private:
    string brand;
    string model;
    int year;

public:
    // Constructor
    Car(string b, string m, int y)
    {
        brand = b;
        model = m;
        year = y;
        cout << "Constructor called: Car object created\n";
    }

    // Display function
    void display()
    {
        cout << "\nCar Details:\n";
        cout << "Brand : " << brand << endl;
        cout << "Model : " << model << endl;
        cout << "Year  : " << year << endl;
    }

    // Destructor
    ~Car()
    {
        cout << "Destructor called: Car object destroyed\n";
    }
};

int main()
{
    Car c1("Toyota", "Fortuner", 2022);

    c1.display();

    return 0;
}