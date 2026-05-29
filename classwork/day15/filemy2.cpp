#include<iostream>
using namespace std;

struct person{
    char name[20];
    int age;
};

void getDetails(struct person *p){
    cout<<"Enter the details of the person"<<endl;

    cout<<"Name: ";
    cin>>p->name;

    cout<<"Age: ";
    cin>>p->age;
}

void printDetails(struct person p){
    cout<<"Person details:"<<endl;
    cout<<"Person name is "<<p.name<<" ";
    cout<<"Person age is "<<p.age<<endl;
}

int main(){
    struct person p1;

    getDetails(&p1);
    printDetails(p1);

    return 0;
}