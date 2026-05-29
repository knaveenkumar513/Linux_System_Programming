#include <iostream>
using namespace std;

class Car {
private:
    string make;
    string model;
    int year;

public:
    // Setter functions
    void setMake(string m) {
        make = m;
    }

    void setModel(string m) {
        model = m;
    }

    void setYear(int y) {
        year = y;
    }

    // Getter functions
    string getMake() {
        return make;
    }

    string getModel() {
        return model;
    }

    int getYear() {
        return year;
    }

    // Display function
    void display() {
        cout << "\nCar Details:\n";
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }
};

int main() {
    Car c;
    string make, model;
    int year;

    cout << "Enter car make: ";
    cin >> make;

    cout << "Enter car model: ";
    cin >> model;

    cout << "Enter manufacturing year: ";
    cin >> year;

    c.setMake(make);
    c.setModel(model);
    c.setYear(year);

    c.display();

    return 0;
}