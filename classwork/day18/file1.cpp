#include<iostream>
using namespace std;
typedef unsigned long long ULL;
void findOdd(ULL,ULL);
void findEven(ULL,ULL);
ULL sumODD=0;
ULL sumEven=0;
int main(){
    ULL start=0;
    ULL end=1900000000;
    findEven(start,end);
    findOdd(start,end);
    cout<<sumEven<<endl;
    cout<<sumODD<<endl;
    return 0;
}
void findOdd(ULL start,ULL end){
    ULL i;
    for(i=start;i<end;i++){
        if(i%2!=0){
            sumODD+=i;
        }
    }
}
void findEven(ULL start,ULL end){
    ULL i;
    for(i=start;i<end;i++){
        if(i%2==0){
            sumEven+=i;
        }
    }

}
