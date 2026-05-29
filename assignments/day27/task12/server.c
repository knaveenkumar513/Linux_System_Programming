#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5000

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    char msg[] = "Welcome to the Server!";

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd < 0)
    {
        perror("Socket");
        exit(1);
    }

    printf("Server socket created successfully\n");

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if(bind(server_fd, (struct sockaddr*)&server_addr,
            sizeof(server_addr)) < 0)
    {
        perror("Bind");
        exit(1);
    }

    printf("Bind successful\n");

    // Listen for clients
    listen(server_fd, 5);

    printf("Server listening on port %d...\n", PORT);

    addr_size = sizeof(client_addr);

    // Accept client connection
    client_fd = accept(server_fd,
                      (struct sockaddr*)&client_addr,
                      &addr_size);

    if(client_fd < 0)
    {
        perror("Accept");
        exit(1);
    }

    printf("Client connected\n");

    // Send message to client
    send(client_fd, msg, strlen(msg) + 1, 0);

    printf("Message sent to client\n");

    // Close sockets
    close(client_fd);
    close(server_fd);

    return 0;
}