#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 1024

int main()
{
    key_t key = 1234;

    // Access existing shared memory
    int shmid = shmget(key, SHM_SIZE, 0666);

    if(shmid < 0)
    {
        perror("shmget");
        return 1;
    }

    // Attach shared memory
    char *str = (char *)shmat(shmid, NULL, 0);

    if(str == (char *)-1)
    {
        perror("shmat");
        return 1;
    }

    // Read message
    printf("Message read from shared memory:\n%s\n", str);

    // Detach shared memory
    shmdt(str);

    // Remove shared memory segment
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}