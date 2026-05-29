#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    pid_t pid;

    // Create child process
    pid = fork();

    if(pid < 0)
    {
        printf("Fork Failed\n");
        return 1;
    }

    // Child Process
    else if(pid == 0)
    {
        printf("Child Process Running\n");

        char *args[] = {"ls", NULL};

        // Execute ls command
        execvp(args[0], args);

        printf("Exec Failed\n");
    }

    // Parent Process
    else
    {
        wait(NULL);

        printf("\nParent Process: Child Terminated\n");
    }

    return 0;
}