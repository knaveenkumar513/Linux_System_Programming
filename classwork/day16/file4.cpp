#include<iostream>
#include<stdlib.h>
using namespace std;

typedef struct node{
    int val;
    struct node *ptr;

}NODE;

int main(){
    NODE n1,n2,n3;
    n1.val=10;
    n1.ptr=nullptr;
    n2.val=20;
    n2.ptr=nullptr;
    n3.val=30;
    n3.ptr=nullptr;

    n1.ptr=&n2;
    n2.ptr=&n3;

    NODE *head=&n1;
    head=&n1;

    cout<<n1.val<<endl;
    cout<<head->val<<endl;

    //head=n1.ptr;
    head=head->ptr;
    cout<<n2.val<<endl;
    cout<<head->val<<endl;

    head=head->ptr;
    cout<<n3.val<<endl;
    cout<<head->val<<endl;


    head=&n1;
    while(head!=nullptr){
        cout<<head->val<<"->";
        head=head->ptr;
    }
    cout<<"Null"<<endl;;
   NODE n5;
   n5.val=50;
   n5.ptr=nullptr;
   n5.ptr=&n2;
   n1.ptr=&n5;
   head=&n1;
   
    while(head!=nullptr){
        cout<<head->val<<"->";
        head=head->ptr;
    }
    cout<<"Null"<<endl;

    n1.ptr=&n2;
    head=&n1;

     while(head!=nullptr){
        cout<<head->val<<"->";
        head=head->ptr;
    }
    cout<<"Null"<<endl;


    

    return 0;
}