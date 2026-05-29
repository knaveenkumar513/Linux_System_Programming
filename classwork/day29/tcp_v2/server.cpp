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
    int server_fd, client_socket;
    struct sockaddr_in server_addr;
    socklen_t addrlen = sizeof(server_addr);
    Employee emp;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket failed");
        return 1;
    }

    // Setup address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        return 1;
    }

    // Listen
    listen(server_fd, 3);
    cout << "Server waiting for client..." << endl;

    // Accept
    client_socket = accept(server_fd, (struct sockaddr*)&server_addr, &addrlen);
    if (client_socket < 0) {
        perror("Accept failed");
        return 1;
    }

    cout << "Client connected!" << endl;

    // Receive employee record
    recv(client_socket, &emp, sizeof(emp), 0);

    // Display
    cout << "\n--- Employee Data Received ---\n";
    cout << "ID     : " << emp.id << endl;
    cout << "Name   : " << emp.name << endl;
    cout << "Salary : " << emp.salary << endl;

    close(client_socket);
    close(server_fd);

    return 0;
}