#include <iostream>
#include <cstdlib>

using namespace std;

typedef struct node
{
    int val;
    struct node *prev;
    struct node *next;
}NODE;

void *createNode();
NODE *insertEnd(NODE *);
void displayList(NODE *);
void displayReverse(NODE *);
NODE* deleteFirst(NODE *head);

int dispMenu();

int main()
{
    NODE *head=nullptr;
    while(1)
    {
        switch(dispMenu())
        {
            case 1:
                head = insertEnd(head);
                break;

            case 2:
                displayList(head);
                break;

            case 3:
                displayReverse(head);
                break;
            case 4:
                deleteFirst(head);
                break;
            case 5:
                exit(EXIT_SUCCESS);

            default:
                cout<<"\nEnter correct choice";
        }
    }
}

int dispMenu()
{
    int ch;

    cout<<"\nDoubly Linked List Menu"<<endl;
    cout<<"\n1. Insert Node";
    cout<<"\n2. Display List";
    cout<<"\n3. Display Reverse";
    cout<<"\n4. Delete at start";
    cout<<"\n5. Exit";
    cout<<"\nChoice: ";

    cin>>ch;
    return ch;
}

void *createNode()
{
    return malloc(sizeof(NODE));
}

NODE *insertEnd(NODE *head)
{
    NODE *temp=nullptr;
    NODE *nn=nullptr;

    nn = (NODE *)createNode();

    cout<<"\nEnter value: ";
    cin>>nn->val;

    nn->next = nullptr;
    nn->prev = nullptr;

    temp = head;

    if(head == nullptr)
    {
        head = nn;
        temp = head;
        return head;
    }
    else
    {
        while(head->next != nullptr)
            head = head->next;

        head->next = nn;
        nn->prev = head;
    }

    head = temp;
    return head;
}

void displayList(NODE *head)
{
    cout<<"\nList is\n";

    while(head != nullptr)
    {
        cout<<head->val<<" <-> ";
        head = head->next;
    }

    cout<<"NULL"<<endl;
}

void displayReverse(NODE *head)
{
    if(head == nullptr)
        return;

    while(head->next != nullptr)
        head = head->next;

    cout<<"\nReverse List is\n";

    while(head != nullptr)
    {
        cout<<head->val<<" <-> ";
        head = head->prev;
    }

    cout<<"NULL"<<endl;
}

NODE* deleteFirst(NODE *head){
    if(head==NULL){
        cout<<"List is empty"<<endl;
        return head;
    }
    NODE *temp=head;
    head=head->next;
    free(temp);
    return head;
}