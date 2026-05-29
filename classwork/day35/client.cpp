// ======================= CLIENT CODE =======================
// File: client.cpp

#include <iostream>
#include <unistd.h>
#include <cstring>
#include <arpa/inet.h>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 8192

// ---------------- MENU ----------------

void displayMenu()
{
    cout << "\n========== NETSTAT UTILITY ==========\n";

    cout << "1. Protocol Statistics\n";
    cout << "2. Routing Table\n";
    cout << "3. TCP Connections\n";
    cout << "4. UDP Connections\n";
    cout << "5. Browser Connections\n";
    cout << "6. LISTEN/ESTABLISHED Connections\n";
    cout << "7. Exit\n";

    cout << "Enter Choice: ";
}

// ---------------- MAIN ----------------

int main()
{
    int clientSocket;

    struct sockaddr_in serverAddr;

    char buffer[BUFFER_SIZE];

    // Create Socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0)
    {
        cout << "Socket Creation Failed\n";
        return -1;
    }

    // Configure Server Address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    // Connect to Server
    if (connect(clientSocket,
               (struct sockaddr*)&serverAddr,
               sizeof(serverAddr)) < 0)
    {
        cout << "Connection Failed\n";
        return -1;
    }

    cout << "Connected to Server Successfully\n";

    while (true)
    {
        displayMenu();

        int choice;

        cin >> choice;

        // Send Choice
        send(clientSocket, &choice, sizeof(choice), 0);

        if (choice == 7)
        {
            cout << "Disconnected from Server\n";
            break;
        }

        // Receive Response
        memset(buffer, 0, BUFFER_SIZE);

        recv(clientSocket, buffer, BUFFER_SIZE, 0);

        cout << "\n========== SERVER RESPONSE ==========\n";

        cout << buffer << endl;
    }

    close(clientSocket);

    return 0;
}