#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

using namespace std;

#define FILE_NAME "emp.dat"

// ---------------- STRUCT ----------------
struct Employee {
    int id;
    char name[50];
    float salary;
    float bonus;
    int rating;
    int level;
    char address[100];
    char phone[15];
    bool active;
};

// ---------------- GENERATE ID ----------------
int generateID() {
    int fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) return 101;

    Employee emp;
    int lastID = 100;

    while (read(fd, &emp, sizeof(emp)) > 0) {
        lastID = emp.id;
    }

    close(fd);
    return lastID + 1;
}

// ---------------- ADD ----------------
void addEmployee() {
    Employee emp;

    emp.id = generateID();
    cout << "Generated ID: " << emp.id << endl;

    cin.ignore(1000, '\n');

    cout << "Name: ";
    cin.getline(emp.name, 50);

    cout << "Salary: ";
    cin >> emp.salary;

    cout << "Bonus: ";
    cin >> emp.bonus;

    cout << "Rating: ";
    cin >> emp.rating;

    cout << "Level: ";
    cin >> emp.level;

    cin.ignore(1000, '\n');

    cout << "Address: ";
    cin.getline(emp.address, 100);

    cout << "Phone: ";
    cin.getline(emp.phone, 15);

    emp.active = true;

    int fd = open(FILE_NAME, O_CREAT | O_WRONLY | O_APPEND, 0644);
    write(fd, &emp, sizeof(emp));
    close(fd);

    cout << "✅ Employee Added\n";
}

// ---------------- DISPLAY ALL ----------------
void displayAll(bool isAdmin) {
    int fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) {
        cout << "No records found\n";
        return;
    }

    Employee emp;

    while (read(fd, &emp, sizeof(emp)) > 0) {

        if (!emp.active && !isAdmin)
            continue;

        cout << "\n-------------------";
        cout << "\nID: " << emp.id;
        cout << "\nName: " << emp.name;
        cout << "\nSalary: " << emp.salary;
        cout << "\nBonus: " << emp.bonus;
        cout << "\nRating: " << emp.rating;
        cout << "\nLevel: " << emp.level;
        cout << "\nAddress: " << emp.address;
        cout << "\nPhone: " << emp.phone;
        cout << "\nActive: " << emp.active << "\n";
    }
    close(fd);
}

// ---------------- DISPLAY ONE ----------------
void displayOne(int id, bool isAdmin) {
    int fd = open(FILE_NAME, O_RDONLY);
    Employee emp;

    while (read(fd, &emp, sizeof(emp)) > 0) {
        if (emp.id == id) {

            if (!emp.active && !isAdmin) {
                cout << "❌ Access Denied\n";
                close(fd);
                return;
            }

            cout << "\nID: " << emp.id;
            cout << "\nName: " << emp.name;
            cout << "\nSalary: " << emp.salary;
            cout << "\nBonus: " << emp.bonus;
            cout << "\nRating: " << emp.rating;
            cout << "\nLevel: " << emp.level;
            cout << "\nAddress: " << emp.address;
            cout << "\nPhone: " << emp.phone;
            cout << "\nActive: " << emp.active << "\n";

            close(fd);
            return;
        }
    }
    cout << "❌ Not Found\n";
    close(fd);
}

// ---------------- ADMIN UPDATE (FULL) ----------------
void adminUpdate(int id) {
    int fd = open(FILE_NAME, O_RDWR);
    Employee emp;

    while (read(fd, &emp, sizeof(emp)) > 0) {
        if (emp.id == id) {

            cout << "Enter new salary: ";
            cin >> emp.salary;

            cout << "Enter new bonus: ";
            cin >> emp.bonus;

            cout << "Enter new rating: ";
            cin >> emp.rating;

            lseek(fd, -sizeof(emp), SEEK_CUR);
            write(fd, &emp, sizeof(emp));

            cout << "✅ Updated by Admin\n";
            close(fd);
            return;
        }
    }
    cout << "❌ Employee Not Found\n";
    close(fd);
}

// ---------------- MANAGER UPDATE ----------------
void managerUpdate(int id) {
    int fd = open(FILE_NAME, O_RDWR);
    Employee emp;

    while (read(fd, &emp, sizeof(emp)) > 0) {
        if (emp.id == id) {

            cout << "Enter new bonus: ";
            cin >> emp.bonus;

            cout << "Enter new rating: ";
            cin >> emp.rating;

            lseek(fd, -sizeof(emp), SEEK_CUR);
            write(fd, &emp, sizeof(emp));

            cout << "✅ Updated by Manager\n";
            close(fd);
            return;
        }
    }
    cout << "❌ Employee Not Found\n";
    close(fd);
}

// ---------------- DEACTIVATE ----------------
void deactivateEmployee(int id) {
    int fd = open(FILE_NAME, O_RDWR);
    Employee emp;

    while (read(fd, &emp, sizeof(emp)) > 0) {
        if (emp.id == id) {

            emp.active = false;

            lseek(fd, -sizeof(emp), SEEK_CUR);
            write(fd, &emp, sizeof(emp));

            cout << "✅ Employee Deactivated\n";
            close(fd);
            return;
        }
    }
    cout << "❌ Not Found\n";
    close(fd);
}

// ---------------- LOGIN ----------------
int login() {
    int id;
    string pass;

    cout << "Enter ID: ";
    cin >> id;

    cout << "Enter Password: ";
    cin >> pass;

    string correct = "emp" + to_string(id);

    if (pass != correct) {
        cout << "❌ Invalid Login\n";
        return -1;
    }

    if (id == 0) return 3;
    else if (id < 100) return 2;
    else return 1;
}

// ---------------- MAIN ----------------
int main() {
    int role = login();
    if (role == -1) return 0;

    int choice;

    while (1) {
        cout << "\n1.Add\n2.Display All\n3.Search\n4.Update\n5.Deactivate\n6.Exit\n";
        cin >> choice;

        switch (choice) {
            case 1:
                if (role != 3)
                    cout << "❌ Only Admin can add\n";
                else
                    addEmployee();
                break;

            case 2:
                displayAll(role == 3);
                break;

            case 3: {
                int id;
                cout << "Enter ID: ";
                cin >> id;
                displayOne(id, role == 3);
                break;
            }

            case 4: {
                int id;
                cout << "Enter ID: ";
                cin >> id;

                if (role == 3)
                    adminUpdate(id);
                else if (role == 2)
                    managerUpdate(id);
                else
                    cout << "❌ Employees cannot update\n";

                break;
            }

            case 5:
                if (role != 3)
                    cout << "❌ Only Admin allowed\n";
                else {
                    int id;
                    cout << "Enter ID: ";
                    cin >> id;
                    deactivateEmployee(id);
                }
                break;

            case 6:
                return 0;
        }
    }
}