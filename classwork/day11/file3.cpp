#include <iostream>
using namespace std;
int main(){

int w;
scanf("%d",&w);
if(w<0){
    printf("Invalid Input");
}
else if(w==0){
    printf("Time estimated: 0 minutes");
}
else if(w<=2000){
    printf("Time estimated: 25 minutes");
}
else if(w<=4000){
    printf("Time estimated: 35 minutes");
}
else if(w<=7000){
    printf("Time estimated: 45 minutes");
}
else{
    printf("Overloaded");
}
return 0;

}