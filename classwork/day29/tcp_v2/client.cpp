#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

#define PORT 8080

struct Employee {
    int id;
    char name[50];
    float salary;
};

int main() {
    int sock;
    struct sockaddr_in server_addr;
    Employee emp;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cout << "Socket creation failed" << endl;
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        cout << "Connection failed" << endl;
        return -1;
    }

    // Input employee data
    cout << "Enter Employee ID: ";
    cin >> emp.id;

    cout << "Enter Employee Name: ";
    cin >> emp.name;

    cout << "Enter Employee Salary: ";
    cin >> emp.salary;

    // Send struct
    send(sock, &emp, sizeof(emp), 0);

    cout << "Employee record sent to server!" << endl;

    close(sock);
    return 0;
}