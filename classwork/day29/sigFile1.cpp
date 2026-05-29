#include <iostream>
#include <signal.h>

using namespace std;

void sigFunc(int sigNum)
{
    cout<<"\nCaught the signal with sigNum: "<<sigNum<<endl;
    if (sigNum == 11)
    {
        cout<<"\nError: Illegal access to the memory address\n";
        exit(EXIT_FAILURE);
    }
}

int main()
{
    int a=10, b=0;
    int res=0;
    char *p = "hello";
    

    // res = a/b;

    cout<<"\nPress control + c to end up the program"<<endl;

    signal(SIGINT, sigFunc);
    signal(SIGHUP, sigFunc);
    signal(SIGCONT, sigFunc);
    signal(SIGQUIT, sigFunc);
    signal(SIGILL, sigFunc);
    signal(SIGSEGV, sigFunc);
    signal(SIGFPE, sigFunc);
    signal(SIGUSR1, sigFunc);

    p[10] = 'z';
    
    
    
    while(1);

    return 0;

}