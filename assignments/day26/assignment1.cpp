#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>

using namespace std;

#define FILE_NAME "data.dat"

// ================= DATA STRUCT =================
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

// ================= ID GENERATION =================
int empCount = 1;
int manCount = 1;

void genEmpId(char* id) {
    sprintf(id, "EMP-%d", empCount++);
}

void genManId(char* id) {
    sprintf(id, "MAN-%d", manCount++);
}

// ================= CREATE =================
void createRecord(const char* id, int role) {
    int fd = open(FILE_NAME, O_CREAT | O_WRONLY | O_APPEND, 0666);

    Record r;
    strcpy(r.id, id);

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

    r.role = role;
    r.active = true;

    write(fd, &r, sizeof(r));
    close(fd);

    cout << "Created ID: " << id << endl;
}

// ================= LOGIN =================
Record login(int &valid) {
    Record r;
    char id[10], pass[20];

    cout << "ID: ";
    cin >> id;

    cout << "Password: ";
    cin >> pass;

    // ADMIN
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
                cout << "Account inactive (left company)\n";
                valid = 0;
                close(fd);
                return r;
            }

            valid = 1;
            close(fd);
            return r;
        }
    }

    close(fd);
    valid = 0;
    cout << "Invalid login or ID not found\n";
    return r;
}

// ================= VIEW SELF =================
void viewSelf(Record u) {
    cout << "\nID: " << u.id
         << "\nName: " << u.name
         << "\nBonus: " << u.bonus
         << "\nRating: " << u.rating
         << "\nAddress: " << u.address
         << "\nPhone: " << u.phone << "\n";
}

// ================= EMPLOYEE UPDATE SELF =================
void employeeUpdateSelf(char* id) {
    int fd = open(FILE_NAME, O_RDWR);
    Record r;

    while (read(fd, &r, sizeof(r)) > 0) {

        if (strcmp(r.id, id) == 0) {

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

// ================= MANAGER VIEW =================
void managerView(Record self) {
    int fd = open(FILE_NAME, O_RDONLY);
    Record r;

    // show self first
    cout << "\n--- SELF ---\n";
    viewSelf(self);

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

// ================= MANAGER UPDATE EMP =================
void managerUpdate() {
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

    cout << "Not allowed / Not found\n";
    close(fd);
}

// ================= ADMIN VIEW ALL =================
void adminView() {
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

// ================= ADMIN UPDATE (ANYTHING) =================
void adminUpdate(const char* id) {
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

// ================= ADMIN MENU =================
void adminMenu() {
    int ch;

    while (1) {
        cout << "\n--- ADMIN ---\n";
        cout << "1.Add Emp\n2.Add Mgr\n3.View All\n4.Update\n5.Exit\n";
        cin >> ch;

        if (ch == 1) {
            char id[10];
            genEmpId(id);
            createRecord(id, 1);
        }
        else if (ch == 2) {
            char id[10];
            genManId(id);
            createRecord(id, 2);
        }
        else if (ch == 3) adminView();
        else if (ch == 4) {
            char id[10];
            cin >> id;
            adminUpdate(id);
        }
        else break;
    }
}

// ================= MANAGER MENU =================
void managerMenu(Record u) {
    int ch;

    while (1) {
        cout << "\n--- MANAGER ---\n";
        cout << "1.View Employees\n2.Search\n3.Update Employee\n4.Update Self\n5.Exit\n";
        cin >> ch;

        if (ch == 1) managerView(u);
        else if (ch == 2) {
            char id[10];
            cin >> id;
            managerView(u);
        }
        else if (ch == 3) managerUpdate();
        else if (ch == 4) {
            cout << "Update Address/Phone\n";
            employeeUpdateSelf(u.id);
        }
        else break;
    }
}

// ================= EMPLOYEE MENU =================
void employeeMenu(Record u) {
    int ch;

    while (1) {
        cout << "\n--- EMPLOYEE ---\n";
        cout << "1.View Self\n2.Update Self\n3.Exit\n";
        cin >> ch;

        if (ch == 1) viewSelf(u);
        else if (ch == 2) employeeUpdateSelf(u.id);
        else break;
    }
}

// ================= MAIN =================
int main() {
    int valid;
    Record u = login(valid);

    if (!valid) return 0;

    if (strcmp(u.id, "0") == 0)
        adminMenu();
    else if (u.role == 2)
        managerMenu(u);
    else
        employeeMenu(u);

    return 0;
}