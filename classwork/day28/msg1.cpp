#include "common.h"
#define MAX_BUF 1024
#define PERMS 0660

using namespace std;

typedef struct msg_buff
{
    long mtype;
    char mbuff[MAX_BUF];
}MSGBUF;

int main()
{
    int msgqid;
    MSGBUF msg;
    key_t key = ftok("/home/student/25SUB5936_U24", 2026);
    // cout<<"\nKey: "<<key<<endl;

    msgqid = msgget(key, PERMS | IPC_CREAT);
    cout<<"msgid: "<<msgqid<<endl;
    if(msgqid < 0)
    {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    msg.mtype = 1;
    cout<<"\nEnter a msg to be sent: ";
    cin>>msg.mbuff;

    msgsnd(msgqid, &msg, strlen(msg.mbuff),0);

    cout<<"\nTransfered data: "<<msg.mbuff<<endl;


    return 0;
}