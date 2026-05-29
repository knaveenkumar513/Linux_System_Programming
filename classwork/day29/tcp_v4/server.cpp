#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

class Employee {
public:
    int id;
    char name[50];
    float salary;
};

int main() {

    int server_fd, client_fd;

    // Employee object
    Employee emp;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Address structure
    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_fd, (struct sockaddr*)&server, sizeof(server));

    // Listen
    listen(server_fd, 1);

    cout << "Server waiting...\n";

    // Accept client
    client_fd = accept(server_fd, NULL, NULL);

    // Receive Employee object
    read(client_fd, &emp, sizeof(emp));

    // Print data
    cout << "\nEmployee Details Received\n";
    cout << "ID: " << emp.id << endl;
    cout << "Name: " << emp.name << endl;
    cout << "Salary: " << emp.salary << endl;

    // Close
    close(client_fd);
    close(server_fd);

    return 0;
}