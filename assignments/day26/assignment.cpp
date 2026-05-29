#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cstdlib>

using namespace std;

class EmployeeSystem {

private:
    struct Employee {
        int id;
        char name[50];
        float salary;
        int status; 
    };

    int role;          
    int loggedInId;    

    
    bool isIdExists(int checkId) {
        Employee emp;

        int fd = open("emp.dat", O_RDONLY);
        if (fd < 0) return false;

        while (read(fd, &emp, sizeof(emp)) > 0) {
            if (emp.id == checkId) {
                close(fd);
                return true;
            }
        }

        close(fd);
        return false;
    }

public:

    EmployeeSystem(int r) {
        role = r;
        loggedInId = -1;

        if (role == 3) {
            cout << "Enter your Employee ID: ";
            cin >> loggedInId;

            if (!isIdExists(loggedInId)) {
                cout << "Invalid ID. Exiting...\n";
                exit(0);
            }
        }
    }

    
    void addEmployee() {
        Employee emp;

        cout << "Enter ID: ";
        cin >> emp.id;

        if (isIdExists(emp.id)) {
            cout << "Error: ID already exists!\n";
            return;
        }

        cin.ignore();
        cout << "Enter Name: ";
        cin.getline(emp.name, 50);

        cout << "Enter Salary: ";
        cin >> emp.salary;

        emp.status = 0;

        int fd = open("emp.dat", O_CREAT | O_WRONLY | O_APPEND, 0644);
        if (fd < 0) { perror("open"); exit(1); }

        write(fd, &emp, sizeof(emp));
        close(fd);

        cout << "Employee added successfully\n";
    }

    
    void displayAll() {
        Employee emp;

        int fd = open("emp.dat", O_RDONLY);
        if (fd < 0) { perror("open"); return; }

        cout << "\n--- Employee List ---\n";

        while (read(fd, &emp, sizeof(emp)) > 0) {

            if (role == 2 && emp.status == 1)
                continue;

            if (role == 3 && emp.id != loggedInId)
                continue;

            cout << emp.id << " | " << emp.name << " | " << emp.salary << endl;
        }

        close(fd);
    }

    
    void searchEmployee(int id) {
        Employee emp;

        int fd = open("emp.dat", O_RDONLY);
        if (fd < 0) { perror("open"); return; }

        while (read(fd, &emp, sizeof(emp)) > 0) {

            if (emp.id == id) {

                if (role == 2 && emp.status == 1) {
                    cout << "Access Denied\n";
                }
                else if (role == 3 && emp.id != loggedInId) {
                    cout << "Access Denied\n";
                }
                else {
                    cout << "Found: " << emp.id << " | " << emp.name << " | " << emp.salary << endl;
                }

                close(fd);
                return;
            }
        }

        cout << "Employee not found\n";
        close(fd);
    }

    
    void updateSalary(int id) {
        Employee emp;

        int fd = open("emp.dat", O_RDWR);
        if (fd < 0) { perror("open"); return; }

        while (read(fd, &emp, sizeof(emp)) > 0) {

            if (emp.id == id) {

                cout << "Enter new salary: ";
                cin >> emp.salary;

                lseek(fd, -sizeof(emp), SEEK_CUR);
                write(fd, &emp, sizeof(emp));

                cout << "Salary updated\n";

                close(fd);
                return;
            }
        }

        cout << "Employee not found\n";
        close(fd);
    }

    
    void markLeft(int id) {
        Employee emp;

        int fd = open("emp.dat", O_RDWR);
        if (fd < 0) { perror("open"); return; }

        while (read(fd, &emp, sizeof(emp)) > 0) {

            if (emp.id == id) {

                emp.status = 1;

                lseek(fd, -sizeof(emp), SEEK_CUR);
                write(fd, &emp, sizeof(emp));

                cout << "Employee marked LEFT\n";

                close(fd);
                return;
            }
        }

        cout << "Employee not found\n";
        close(fd);
    }

   
    void updateOwnName() {
        Employee emp;

        int fd = open("emp.dat", O_RDWR);
        if (fd < 0) { perror("open"); return; }

        while (read(fd, &emp, sizeof(emp)) > 0) {

            if (emp.id == loggedInId) {

                cin.ignore();
                cout << "Enter new name: ";
                cin.getline(emp.name, 50);

                lseek(fd, -sizeof(emp), SEEK_CUR);
                write(fd, &emp, sizeof(emp));

                cout << "Name updated successfully\n";

                close(fd);
                return;
            }
        }

        cout << "Record not found\n";
        close(fd);
    }

    
    void menu() {
        int choice;

        while (true) {

            cout << "\n========== MENU ==========\n";

            if (role == 1) {
                cout << "1. Add Employee\n";
                cout << "2. Update Salary\n";
                cout << "3. Mark Employee Left\n";
            }

            if (role == 3) {
                cout << "7. Update My Name\n";
            }

            cout << "4. Display\n";
            cout << "5. Search\n";
            cout << "6. Exit\n";

            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {

            case 1:
                if (role != 1) { cout << "Access Denied\n"; break; }
                addEmployee();
                break;

            case 2:
                if (role != 1) { cout << "Access Denied\n"; break; }
                {
                    int id;
                    cout << "Enter ID: ";
                    cin >> id;
                    updateSalary(id);
                }
                break;

            case 3:
                if (role != 1) { cout << "Access Denied\n"; break; }
                {
                    int id;
                    cout << "Enter ID: ";
                    cin >> id;
                    markLeft(id);
                }
                break;

            case 4:
                displayAll();
                break;

            case 5:
                {
                    int id;
                    cout << "Enter ID: ";
                    cin >> id;
                    searchEmployee(id);
                }
                break;

            case 6:
                exit(0);

            case 7:
                if (role != 3) { cout << "Access Denied\n"; break; }
                updateOwnName();
                break;

            default:
                cout << "Invalid choice\n";
            }
        }
    }
};


int main() {
    int role;

    cout << "LOGIN (1=Admin, 2=Manager, 3=Employee): ";
    cin >> role;

    EmployeeSystem sys(role);
    sys.menu();

    return 0;
}