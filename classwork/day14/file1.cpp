#include<iostream>
using namespace std;
void greet(const char*);
int main(){
    void (*Ptr)(const char *)=&greet;
    Ptr("naveen");
    Ptr("kumar");
    return 0;
}void greet(const char *name){
    cout<<" Hello "<<name<<endl;
}