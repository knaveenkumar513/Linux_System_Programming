#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

#define PORT 5000

class Book
{
public:
    int book_id;
    char book_name[50];
    char author[50];

    void displayData()
    {
        cout << "\n===== BOOK RECORD =====\n";

        cout << "Book ID    : " << book_id << endl;
        cout << "Book Name  : " << book_name << endl;
        cout << "Author Name: " << author << endl;

        cout << "=======================\n";
    }
};

class Server
{
private:
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

public:
    void startServer()
    {
        Book b;

        // Create socket
        server_fd = socket(AF_INET, SOCK_STREAM, 0);

        if(server_fd < 0)
        {
            perror("Socket");
            exit(1);
        }

        cout << "Server Socket Created\n";

        // Configure address
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);
        server_addr.sin_addr.s_addr = INADDR_ANY;

        // Bind
        if(bind(server_fd,
               (struct sockaddr*)&server_addr,
               sizeof(server_addr)) < 0)
        {
            perror("Bind");
            exit(1);
        }

        cout << "Bind Successful\n";

        // Listen
        listen(server_fd, 5);

        cout << "Server Listening on Port " << PORT << endl;

        addr_size = sizeof(client_addr);

        // Accept client
        client_fd = accept(server_fd,
                          (struct sockaddr*)&client_addr,
                          &addr_size);

        if(client_fd < 0)
        {
            perror("Accept");
            exit(1);
        }

        cout << "Client Connected\n";

        // Receive data
        recv(client_fd, &b, sizeof(b), 0);

        // Display received data
        b.displayData();

        close(client_fd);
        close(server_fd);
    }
};

int main()
{
    Server s;
    s.startServer();

    return 0;
}