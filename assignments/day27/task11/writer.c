#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

#define SHM_SIZE 1024

int main()
{
    key_t key = 1234;

    // Create shared memory
    int shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);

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

    // Write message
    strcpy(str, "Hello from Writer Process!");

    printf("Message written to shared memory:\n%s\n", str);

    // Detach shared memory
    shmdt(str);

    return 0;
}