#include<iostream>
#include<stdexcept>
#include<exception>
using namespace std;
int main(){
    int *ptr=nullptr;
try{
    ptr=(int *)malloc(999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999*9999999);
}
catch(const exception &e){
cerr<<"Exception"<<e.what()<<endl;
}

free(ptr);
    return 0;
}