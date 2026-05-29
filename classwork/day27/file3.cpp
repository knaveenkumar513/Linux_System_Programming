#include <iostream>
#include <unistd.h>
#include <sys/types.h>
using namespace std;
typedef unsigned long long ULL;
int main(){
    pid_t PID;  
    cout<<"\nWelcome\n";
    PID=fork();
    if(PID==0){
        sleep(20);
        cout<<"\nChild process started"<<endl;
        for(ULL i=0;i<1090000;i++){
                if(i%2==0){
                    cout<<"\nEven = "<<i;                }
        }
        cout<<"\nChild process ended pid"<<getpid()<<endl;
    }
    else{
   
        cout<<"\nParent process started"<<endl;
        for(ULL i=0;i<1090000;i++){
                if(i%2!=0){
                    cout<<"\nOdd = "<<i;                }
        }
        cout<<"\nParent process ended pid"<<getpid()<<endl;
    }
    cout<<"\nEnd of the progam\n"<<endl;

    return 0;
}