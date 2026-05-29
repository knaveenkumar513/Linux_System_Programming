#pragma once

#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

#define MAX_BUFF 1024
#define PORT 4005

using namespace std;

typedef struct sockaddr_in SA_IN;

// Employee Structure
struct Employee
{
    int id;
    char name[50];
    float salary;
};

class MySocket
{
private:
    int sfd;
    int csfd;
    int portNo;
    char ipaddr[30];

    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    socklen_t len, client_len;

public:
    MySocket();
    ~MySocket();

    int conn_s(char **);
    int conn_c(char **);

    int CAccept();

    SA_IN getServerAddr();
    SA_IN getClientAddr();

    socklen_t getLengthAddr();

    int getClientSFD();

    void closeSFD();
    void closeCSFD();
};