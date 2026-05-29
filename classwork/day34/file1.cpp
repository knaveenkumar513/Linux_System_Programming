#include <iostream>
#include <string>
#include <memory>
// ===== FACTORY PATTERN =====
// Product interface
class Employee {
public:
virtual void work() = 0;
virtual ~Employee() = default;
};
// Concrete products
class Engineer : public Employee {
public:
void work() override {
std::cout << "Engineer writing code...\n";
}
};
class Manager : public Employee {
public:
void work() override {
std::cout << "Manager leading team...\n";
}
};
class Intern : public Employee {
public:
void work() override {
    std::cout << "Intern learning...\n";
}
};
// Factory - creates objects without knowing exact type
class EmployeeFactory {
public:
static std::unique_ptr<Employee> create(const std::string& type) {
if (type == "engineer") {
return std::make_unique<Engineer>();
} else if (type == "manager") {
return std::make_unique<Manager>();
} else if (type == "intern") {
return std::make_unique<Intern>();
}
return nullptr;
// Unknown type
}
};
// Usage - no need to know specific class!
int main() {
std::cout << "=== Factory Pattern ===\n\n";
auto emp1 = EmployeeFactory::create("engineer");
auto emp2 = EmployeeFactory::create("manager");
auto emp3 = EmployeeFactory::create("intern");
emp1->work();
emp2->work();
emp3->work();
std::cout << "\n✓ Add new employee types without changing client code\n";
return 0;
}