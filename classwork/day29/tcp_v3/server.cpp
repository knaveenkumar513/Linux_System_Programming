#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;
int main(){
    int server_fd=socket(AF_INET,SOCK_STREAM,0);//creates socket
    struct sockaddr_in address;
    address.sin_family=AF_INET;
    address.sin_port=htons(8080);
    address.sin_addr.s_addr=INADDR_ANY;
    bind(server_fd,(struct sockaddr*)&address,sizeof(address));
    listen(server_fd,3);
    int new_socket=accept(server_fd,NULL,NULL);
    char buffer[1024]={0};
    read(new_socket,buffer,1024);
    cout<<"Client says: "<<buffer<<endl;
    send(new_socket,"Hello client",strlen("Hello client"),0);
    close(new_socket);
    close(server_fd);
    return 0;
}