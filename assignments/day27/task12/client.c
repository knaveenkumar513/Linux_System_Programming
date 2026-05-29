#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5000

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    char buffer[1024];

    // Create socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(client_fd < 0)
    {
        perror("Socket");
        exit(1);
    }

    printf("Client socket created successfully\n");

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if(connect(client_fd,
              (struct sockaddr*)&server_addr,
              sizeof(server_addr)) < 0)
    {
        perror("Connect");
        exit(1);
    }

    printf("Connected to server\n");

    // Receive message
    recv(client_fd, buffer, sizeof(buffer), 0);

    printf("Message from server:\n%s\n", buffer);

    // Close socket
    close(client_fd);

    return 0;
}