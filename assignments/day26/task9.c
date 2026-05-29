#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>

int main()
{
    // List files and directories
    printf("Current Directory Files:\n");
    system("ls");

    // Change directory to /tmp
    if(chdir("/tmp") == 0)
    {
        printf("\nChanged directory to /tmp\n");
    }
    else
    {
        printf("Failed to change directory\n");
        return 1;
    }

    // Create new directory testdir with permission 755
    if(mkdir("testdir", 0755) == 0)
    {
        printf("Directory 'testdir' created successfully\n");
    }
    else
    {
        printf("Directory may already exist\n");
    }

    return 0;
}