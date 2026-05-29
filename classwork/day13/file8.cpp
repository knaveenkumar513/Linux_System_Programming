/*
thumb rules

1. [] to *
    ex: op[] <=> *op vice versa
        op[1] <=> *(op+1) 

2. &* => nullify each other
    ex: &*op <=> op


*/

#include <iostream>

using namespace std;

void display(int *,int);

int main()
{
    int arr[3] = {101,201,301};
    
    display(arr,3);

    printf("\n\n");

    return 0;

}

void display(int *ptr, int count)
{
    for(int i=0;i<count;i++, ptr++)
        cout<<*ptr<<endl;
}