// task2.cpp
#include <iostream>
using namespace std;

class Car
{
private:
    string make;
    string model;
    int year;

public:
    // Constructor
    Car(string make, string model, int year)
    {
        this->make = make;
        this->model = model;
        this->year = year;

        cout << "Constructor called: Car object created!" << endl;
    }

    // Function to display car details
    void displayCar()
    {
        cout << "\nCar Details:" << endl;
        cout << "Make  : " << make << endl;
        cout << "Model : " << model << endl;
        cout << "Year  : " << year << endl;
    }

    // Destructor
    ~Car()
    {
        cout << "Destructor called: Car object destroyed!" << endl;
    }
};

int main()
{
    Car c1("Honda", "Civic", 2023);

    c1.displayCar();

    return 0;
}