#include "common.h"

int main(int argc, char *argv[])
{
    MySocket S;

    int sfd = S.conn_c(argv);

    Employee emp;

    cout<<"Enter Employee ID : ";
    cin>>emp.id;

    cin.ignore();

    cout<<"Enter Employee Name : ";
    cin.getline(emp.name, 50);

    cout<<"Enter Employee Salary : ";
    cin>>emp.salary;

    // Send structure to server
    write(sfd, &emp, sizeof(emp));

    cout<<"\nEmployee Record Sent Successfully\n";

    S.closeSFD();

    return 0;
}