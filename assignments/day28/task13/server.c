#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    int sockfd;
    char buffer[BUFFER_SIZE];

    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("Socket");
        exit(1);
    }

    printf("UDP Server Socket Created\n");

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(sockfd,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    addr_size = sizeof(client_addr);

    // Receive message from client
    recvfrom(sockfd,
             buffer,
             BUFFER_SIZE,
             0,
             (struct sockaddr *)&client_addr,
             &addr_size);

    printf("Message from Client: %s\n", buffer);

    // Send response
    char msg[] = "Hello from Server";

    sendto(sockfd,
           msg,
           strlen(msg) + 1,
           0,
           (struct sockaddr *)&client_addr,
           addr_size);

    printf("Reply sent to client\n");

    close(sockfd);

    return 0;
}