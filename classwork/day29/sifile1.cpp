#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <fstream>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include<signal.h>
using namespace std;
void
int main(){

    int a=10,b=0;
    int res=0;
    char *p="hello";
    p[10]='z';
    res=a/b;
    cout<<"press control c to end up the program"<<endl;
    signal(SIGINT,sigfun);
    while(1);
    return 0;
}