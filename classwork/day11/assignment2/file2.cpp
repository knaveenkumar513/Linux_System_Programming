#include<iostream>
using namespace std;
int main(){
    int digit;
    int sum=0;
    int product=1;
    cout<<"Enter the digit: "<<endl;
    
    cin>>digit;
    if(digit>0){
    while(digit>0){
        sum=digit%10+sum;
        if(digit%10 !=0){
            product=product*(digit%10);
        }
        digit=digit/10;
    }
        cout<<"The Sum and Product of digits are : "<<sum<<" "<<product<<endl;
}
else{
    cout<<"Enter The Valid Input "<<endl;
}
        return 0;
}