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

    struct sockaddr_in server_addr;
    socklen_t addr_size;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("Socket");
        exit(1);
    }

    printf("UDP Client Socket Created\n");

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send message
    char msg[] = "Hello from Client";

    sendto(sockfd,
           msg,
           strlen(msg) + 1,
           0,
           (struct sockaddr *)&server_addr,
           sizeof(server_addr));

    printf("Message sent to server\n");

    addr_size = sizeof(server_addr);

    // Receive reply
    recvfrom(sockfd,
             buffer,
             BUFFER_SIZE,
             0,
             (struct sockaddr *)&server_addr,
             &addr_size);

    printf("Message from Server: %s\n", buffer);

    close(sockfd);

    return 0;
}