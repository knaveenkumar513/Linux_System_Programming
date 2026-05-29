#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;
int main(){
    int sock=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_port=htons(8080);
    inet_pton(AF_INET,"127.0.0.1",&serv_addr.sin_addr);
    connect(sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr));
    send(sock,"Hello Server",strlen("Hello Server"),0);
    char buffer[1024]={0};
    read(sock,buffer,1024);
    cout<<"Server says: "<<buffer<<endl;
    close(sock);

    return 0;
}