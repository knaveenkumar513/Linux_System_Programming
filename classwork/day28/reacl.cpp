#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>

using namespace std;

class Employee
{
public:
    int id;
    char name[20];

    void display()
    {
        cout << "\nEmployee Details\n";
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
    }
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

    if(emp == (void *)-1)
    {
        perror("shmat");
        return 1;
    }

    emp->display();

    shmdt(emp);

    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}