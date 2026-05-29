#include "common.h"

using namespace std;

int server_fd;

void sigHandler(int sigNum)
{
    if(sigNum == SIGINT)
    {
        cout<<"\nClosing Server Socket\n";

        close(server_fd);

        exit(EXIT_SUCCESS);
    }
}

int main(int argc, char *argv[])
{
    if(argc != 3)
    {
        cout<<"Usage: ./s <IP> <PORT>\n";
        return 0;
    }

    MySocket S;

    signal(SIGINT, sigHandler);

    int sfd = S.conn_s(argv);

    server_fd = sfd;

    while(1)
    {
        int csfd = S.CAccept();

        if(fork() == 0)
        {
            S.closeSFD();

            Employee emp;

            read(csfd, &emp, sizeof(emp));

            cout<<"\n===== Employee Record =====\n";

            cout<<"Employee ID : "<<emp.id<<endl;
            cout<<"Employee Name : "<<emp.name<<endl;
            cout<<"Employee Salary : "<<emp.salary<<endl;

            cout<<"===========================\n";

            close(csfd);

            exit(EXIT_SUCCESS);
        }

        close(csfd);
    }

    return 0;
}