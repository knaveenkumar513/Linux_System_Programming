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

    void getData()
    {
        cout << "Enter Book ID: ";
        cin >> book_id;

        cin.ignore();

        cout << "Enter Book Name: ";
        cin.getline(book_name, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);
    }
};

class Client
{
private:
    int sockfd;
    struct sockaddr_in server_addr;

public:
    void startClient()
    {
        Book b;

        // Create socket
        sockfd = socket(AF_INET, SOCK_STREAM, 0);

        if(sockfd < 0)
        {
            perror("Socket");
            exit(1);
        }

        cout << "Client Socket Created\n";

        // Configure server address
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        // Connect
        if(connect(sockfd,
                  (struct sockaddr*)&server_addr,
                  sizeof(server_addr)) < 0)
        {
            perror("Connect");
            exit(1);
        }

        cout << "Connected to Server\n";

        // Get data
        b.getData();

        // Send data
        send(sockfd, &b, sizeof(b), 0);

        cout << "\nBook Record Sent to Server\n";

        close(sockfd);
    }
};

int main()
{
    Client c;
    c.startClient();

    return 0;
}