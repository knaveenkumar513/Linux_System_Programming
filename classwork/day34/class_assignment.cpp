#include <iostream>
#include <memory>
#include <string>

using namespace std;

// ===== PRODUCT INTERFACE =====
class Toy {
public:
    virtual void play() = 0;

    virtual ~Toy() = default;
};

// ===== CONCRETE PRODUCTS =====

// Car Toy
class CarToy : public Toy {
public:
    void play() override {
        cout << "Playing with car toy 🚗\n";
    }
};

// Robot Toy
class RobotToy : public Toy {
public:
    void play() override {
        cout << "Robot toy is walking 🤖\n";
    }
};

// Teddy Bear Toy
class TeddyToy : public Toy {
public:
    void play() override {
        cout << "Hugging teddy bear 🧸\n";
    }
};

// ===== FACTORY CLASS =====
class ToyFactory {
public:

    static unique_ptr<Toy> createToy(const string& type) {

        if (type == "car") {
            return make_unique<CarToy>();
        }

        else if (type == "robot") {
            return make_unique<RobotToy>();
        }

        else if (type == "teddy") {
            return make_unique<TeddyToy>();
        }

        return nullptr;
    }
};

// ===== CLIENT CODE =====
int main() {

    cout << "=== Toy Factory ===\n\n";

    auto toy1 = ToyFactory::createToy("car");
    auto toy2 = ToyFactory::createToy("robot");
    auto toy3 = ToyFactory::createToy("teddy");

    toy1->play();
    toy2->play();
    toy3->play();

    return 0;
}