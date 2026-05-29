#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>

using namespace std;

struct Employee
{
    int id;
    char name[20];
};

int main()
{
    key_t key = 1234;

    int shmid = shmget(key, sizeof(Employee), 0666 | IPC_CREAT);

    if(shmid == -1)
    {
        perror("shmget");
        return 1;
    }

    Employee *emp = (Employee *)shmat(shmid, NULL, 0);

    cout << "Enter ID: ";
    cin >> emp->id;

    cout << "Enter Name: ";
    cin >> emp->name;

    cout << "\nData Written Successfully\n";

    shmdt(emp);

    return 0;
}