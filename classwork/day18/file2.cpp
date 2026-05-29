#include<iostream>
#include<pthread.h>
#include<unistd.h>
using namespace std;

void* myThreadFunction(void* args){
    sleep(1);
    cout << "\nHello this is a cpp programming class\n";
    return nullptr;
}

int main(){
    pthread_t t1;   // fixed typo

    cout << "\nBefore thread is created\n";

    pthread_create(&t1, NULL, myThreadFunction, NULL);

    cout << "\nThread id: " << t1 << endl;

    pthread_join(t1, NULL);

    cout << "\nAfter the thread\n";

    return 0;
}