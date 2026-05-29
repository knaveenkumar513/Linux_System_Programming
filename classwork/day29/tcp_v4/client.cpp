#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

using namespace std;

class Employee {
public:
    int id;
    char name[50];
    float salary;
};

int main() {

    int sock;

    // Employee object
    Employee emp;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect
    connect(sock, (struct sockaddr*)&server, sizeof(server));

    // Input employee data
    cout << "Enter ID: ";
    cin >> emp.id;

    cout << "Enter Name: ";
    cin >> emp.name;

    cout << "Enter Salary: ";
    cin >> emp.salary;

    // Send object
    send(sock, &emp, sizeof(emp), 0);

    cout << "\nEmployee object sent to server\n";

    // Close
    close(sock);

    return 0;
}