#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>

using namespace std;

class Employee
{
public:
    int id;
    char name[20];

    void getData()
    {
        cout << "Enter ID: ";
        cin >> id;

        cout << "Enter Name: ";
        cin >> name;
    }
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

    if(emp == (void *)-1)
    {
        perror("shmat");
        return 1;
    }

    emp->getData();

    cout << "\nData Written to Shared Memory\n";

    shmdt(emp);

    return 0;
}