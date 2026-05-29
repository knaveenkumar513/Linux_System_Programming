// ======================= SERVER CODE =======================
// File: server.cpp

#include <iostream>
#include <unistd.h>
#include <cstring>
#include <arpa/inet.h>
#include <pthread.h>
#include <sstream>
#include <cstdio>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 4096

// ---------------- LOG FUNCTION ----------------

void writeLog(string level, string message)
{
    cout << "[" << level << "] " << message << endl;
}

// ---------------- EXECUTE COMMAND ----------------

string executeCommand(string command)
{
    char buffer[BUFFER_SIZE];
    string result = "";

    FILE* pipe = popen(command.c_str(), "r");

    if (!pipe)
    {
        return "Command Execution Failed\n";
    }

    while (fgets(buffer, sizeof(buffer), pipe) != NULL)
    {
        result += buffer;
    }

    pclose(pipe);

    return result;
}

// ---------------- PROCESS CLIENT REQUEST ----------------

string processRequest(int choice)
{
    switch(choice)
    {
        case 1:
            return executeCommand("netstat -s");

        case 2:
            return executeCommand("netstat -r");

        case 3:
            return executeCommand("netstat -tn");

        case 4:
            return executeCommand("netstat -un");

        case 5:
            return executeCommand("netstat -tanp | grep -i firefox");

        case 6:
            return executeCommand("netstat -tanp | grep -E 'LISTEN|ESTABLISHED'");

        default:
            return "Invalid Option Selected\n";
    }
}

// ---------------- THREAD FUNCTION ----------------

void* handleClient(void* arg)
{
    int clientSocket = *((int*)arg);

    writeLog("INFO", "Client Connected");

    while (true)
    {
        int choice;

        int bytesReceived = recv(clientSocket, &choice, sizeof(choice), 0);

        if (bytesReceived <= 0)
        {
            writeLog("WARNING", "Client Disconnected");
            break;
        }

        writeLog("DEBUG", "Request Received");

        if (choice == 7)
        {
            writeLog("INFO", "Closing Client Connection");
            break;
        }

        string response = processRequest(choice);

        send(clientSocket, response.c_str(), response.length(), 0);
    }

    close(clientSocket);

    pthread_exit(NULL);
}

// ---------------- MAIN ----------------

int main()
{
    int serverSocket, clientSocket;

    struct sockaddr_in serverAddr, clientAddr;

    socklen_t clientSize = sizeof(clientAddr);

    // Create Socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0)
    {
        writeLog("FATAL", "Socket Creation Failed");
        return -1;
    }

    writeLog("INFO", "Socket Created");

    // Configure Server
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(serverSocket,
             (struct sockaddr*)&serverAddr,
             sizeof(serverAddr)) < 0)
    {
        writeLog("FATAL", "Bind Failed");
        return -1;
    }

    writeLog("INFO", "Bind Successful");

    // Listen
    listen(serverSocket, 5);

    writeLog("INFO", "Server Listening...");

    while (true)
    {
        // Accept Client
        clientSocket = accept(serverSocket,
                              (struct sockaddr*)&clientAddr,
                              &clientSize);

        if (clientSocket < 0)
        {
            writeLog("WARNING", "Client Accept Failed");
            continue;
        }

        pthread_t threadId;

        pthread_create(&threadId,
                       NULL,
                       handleClient,
                       (void*)&clientSocket);

        pthread_detach(threadId);
    }

    close(serverSocket);

    return 0;
}