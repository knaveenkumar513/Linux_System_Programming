#include <iostream>
#include <memory>   // for unique_ptr
using namespace std;

class Car {
public:
    Car() {
        cout << "Car Created" << endl;
    }

    void drive() {
        cout << "Car is driving" << endl;
    }

    ~Car() {
        cout << "Car Destroyed" << endl;
    }
};

int main() {

  
    unique_ptr<Car> carPtr = make_unique<Car>();

   
    carPtr->drive();

    return 0;
}