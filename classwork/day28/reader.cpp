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

    int shmid = shmget(key, sizeof(Employee), 0666);

    if(shmid == -1)
    {
        perror("shmget");
        return 1;
    }

    Employee *emp = (Employee *)shmat(shmid, NULL, 0);

    cout << "\nEmployee Data\n";

    cout << "ID: " << emp->id << endl;
    cout << "Name: " << emp->name << endl;

    shmdt(emp);

    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}