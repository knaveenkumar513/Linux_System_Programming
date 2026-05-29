#include<iostream>

#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include<stdio.h>
#include<stdlib.h>

using namespace std;

union semun{
    int val;
    struct semid_ds *buf;
    unsigned short *array;
}
int main(){
key_t key=ftok("home/student/25SUB5936_U24",65);
int semid=semget(key,1,0666 | IPC_CREAT);
if(semid<0){
    perror("semget");
    exit(EXIT_FAILURE);
}
union semun se;
su.val=1;
if(semctl(semid,0,SETVAL,su)<0){
    perror("semctl");
    exit(EXIT_FAILURE);
}

cout<<"\n Shared memory semaphores initialized \n";
   return 0;
}
