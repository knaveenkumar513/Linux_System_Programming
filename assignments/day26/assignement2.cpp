#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>

using namespace std;

#define FILE_NAME "data.dat"

// ================= BASE DATA MODEL =================
class Record {
public:
    char id[10];
    char password[20];
    char name[50];
    float salary;
    float bonus;
    int rating;
    char address[100];
    char phone[15];
    bool active;
    int role; // 1 emp, 2 mgr
};

// ================= UTIL =================
int empCount = 1;
int manCount = 1;

void genEmpId(char* id) {
    sprintf(id, "EMP-%d", empCount++);
}

void genManId(char* id) {
    sprintf(id, "MAN-%d", manCount++);
}

// ================= ADMIN CLASS =================
class Admin {
public:

    void createEmployee() {
        int fd = open(FILE_NAME, O_CREAT | O_WRONLY | O_APPEND, 0666);

        Record r;
        genEmpId(r.id);

        cout << "Set Password: ";
        cin >> r.password;

        cout << "Name: ";
        cin >> r.name;

        cout << "Salary: ";
        cin >> r.salary;

        cout << "Bonus: ";
        cin >> r.bonus;

        cout << "Rating: ";
        cin >> r.rating;

        cout << "Address: ";
        cin >> r.address;

        cout << "Phone: ";
        cin >> r.phone;

        r.role = 1;
        r.active = true;

        write(fd, &r, sizeof(r));
        close(fd);

        cout << "Created EMP: " << r.id << endl;
    }

    void createManager() {
        int fd = open(FILE_NAME, O_CREAT | O_WRONLY | O_APPEND, 0666);

        Record r;
        genManId(r.id);

        cout << "Set Password: ";
        cin >> r.password;

        cout << "Name: ";
        cin >> r.name;

        cout << "Salary: ";
        cin >> r.salary;

        cout << "Bonus: ";
        cin >> r.bonus;

        cout << "Rating: ";
        cin >> r.rating;

        cout << "Address: ";
        cin >> r.address;

        cout << "Phone: ";
        cin >> r.phone;

        r.role = 2;
        r.active = true;

        write(fd, &r, sizeof(r));
        close(fd);

        cout << "Created MGR: " << r.id << endl;
    }

    void viewAll() {
        int fd = open(FILE_NAME, O_RDONLY);
        Record r;

        while (read(fd, &r, sizeof(r)) > 0) {
            cout << "\n[" << (r.role == 1 ? "EMP" : "MGR") << "] "
                 << r.id
                 << " Name:" << r.name
                 << " Active:" << r.active;
        }

        close(fd);
    }

    void updateAny(const char* id) {
        int fd = open(FILE_NAME, O_RDWR);
        Record r;

        while (read(fd, &r, sizeof(r)) > 0) {

            if (strcmp(r.id, id) == 0) {

                cout << "Name: "; cin >> r.name;
                cout << "Salary: "; cin >> r.salary;
                cout << "Bonus: "; cin >> r.bonus;
                cout << "Rating: "; cin >> r.rating;
                cout << "Address: "; cin >> r.address;
                cout << "Phone: "; cin >> r.phone;
                cout << "Active (1/0): "; cin >> r.active;

                lseek(fd, -sizeof(r), SEEK_CUR);
                write(fd, &r, sizeof(r));

                cout << "Updated\n";
                close(fd);
                return;
            }
        }

        cout << "Not found\n";
        close(fd);
    }
};

// ================= MANAGER CLASS =================
class Manager {
public:
    Record self;

    void viewEmployees() {
        int fd = open(FILE_NAME, O_RDONLY);
        Record r;

        cout << "\n--- ACTIVE EMPLOYEES ---\n";

        while (read(fd, &r, sizeof(r)) > 0) {
            if (r.role == 1 && r.active) {
                cout << "\nEMP " << r.id
                     << " Name:" << r.name
                     << " Bonus:" << r.bonus
                     << " Rating:" << r.rating;
            }
        }

        close(fd);
    }

    void updateEmployee() {
        char id[10];
        cout << "Employee ID: ";
        cin >> id;

        int fd = open(FILE_NAME, O_RDWR);
        Record r;

        while (read(fd, &r, sizeof(r)) > 0) {

            if (strcmp(r.id, id) == 0 && r.role == 1 && r.active) {

                cout << "Bonus: ";
                cin >> r.bonus;

                cout << "Rating: ";
                cin >> r.rating;

                lseek(fd, -sizeof(r), SEEK_CUR);
                write(fd, &r, sizeof(r));

                cout << "Updated\n";
                close(fd);
                return;
            }
        }

        cout << "Not allowed\n";
        close(fd);
    }

    void viewSelf() {
        cout << "\n--- SELF ---\n";
        cout << "ID: " << self.id
             << "\nName: " << self.name
             << "\nBonus: " << self.bonus
             << "\nRating: " << self.rating
             << "\nAddress: " << self.address
             << "\nPhone: " << self.phone << "\n";
    }
};

// ================= EMPLOYEE CLASS =================
class Employee {
public:
    Record self;

    void viewSelf() {
        cout << "\nID: " << self.id
             << "\nName: " << self.name
             << "\nBonus: " << self.bonus
             << "\nRating: " << self.rating
             << "\nAddress: " << self.address
             << "\nPhone: " << self.phone << "\n";
    }

    void updateSelf() {
        int fd = open(FILE_NAME, O_RDWR);
        Record r;

        while (read(fd, &r, sizeof(r)) > 0) {

            if (strcmp(r.id, self.id) == 0) {

                cout << "New Address: ";
                cin >> r.address;

                cout << "New Phone: ";
                cin >> r.phone;

                lseek(fd, -sizeof(r), SEEK_CUR);
                write(fd, &r, sizeof(r));

                cout << "Updated\n";
                close(fd);
                return;
            }
        }

        close(fd);
    }
};

// ================= LOGIN (SIMPLE) =================
Record login(int &valid) {
    Record r;
    char id[10], pass[20];

    cout << "ID: ";
    cin >> id;

    cout << "Password: ";
    cin >> pass;

    if (strcmp(id, "0") == 0 && strcmp(pass, "root") == 0) {
        strcpy(r.id, "0");
        r.role = 0;
        valid = 1;
        return r;
    }

    int fd = open(FILE_NAME, O_RDONLY);

    while (read(fd, &r, sizeof(r)) > 0) {

        if (strcmp(r.id, id) == 0 &&
            strcmp(r.password, pass) == 0) {

            if (!r.active) {
                cout << "Inactive account\n";
                valid = 0;
                close(fd);
                return r;
            }

            valid = 1;
            close(fd);
            return r;
        }
    }

    valid = 0;
    cout << "Invalid login\n";
    close(fd);
    return r;
}

// ================= MAIN =================
int main() {
    int valid;
    Record r = login(valid);

    if (!valid) return 0;

    Admin admin;
    Manager mgr;
    Employee emp;

    if (strcmp(r.id, "0") == 0) {
        int ch;
        while (1) {
            cout << "\nADMIN MENU\n1.Emp\n2.Mgr\n3.View\n4.Update\n5.Exit\n";
            cin >> ch;

            if (ch == 1) admin.createEmployee();
            else if (ch == 2) admin.createManager();
            else if (ch == 3) admin.viewAll();
            else if (ch == 4) {
                char id[10];
                cin >> id;
                admin.updateAny(id);
            }
            else break;
        }
    }
    else if (r.role == 2) {
        mgr.self = r;

        int ch;
        while (1) {
            cout << "\nMANAGER\n1.View Emp\n2.Update Emp\n3.Self\n4.Exit\n";
            cin >> ch;

            if (ch == 1) mgr.viewEmployees();
            else if (ch == 2) mgr.updateEmployee();
            else if (ch == 3) mgr.viewSelf();
            else break;
        }
    }
    else {
        emp.self = r;

        int ch;
        while (1) {
            cout << "\nEMPLOYEE\n1.Self\n2.Update Self\n3.Exit\n";
            cin >> ch;

            if (ch == 1) emp.viewSelf();
            else if (ch == 2) emp.updateSelf();
            else break;
        }
    }

    return 0;
}