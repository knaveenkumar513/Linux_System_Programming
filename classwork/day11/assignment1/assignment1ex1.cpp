#include<iostream>
using namespace std;
int main(){
float c,f;
int choice ;
cout<< "1. Celicius to Fahrenheit"<<endl;
cout<< "2. Fahrenheit to Celicius"<<endl;
cout<< "Enter Choice: "<<endl;
cin>>choice;
if(choice==1){
    cout<<"Enter Celicius: "<<endl;
    cin>>c;
    f=(c*9/5)+32;
    cout<<"Fahrenheit = "<<f;
}
else{
    cout<<"Enter Fahrenheit: "<<endl;
    cin>>f;
    c=(f-32)*5/9;
    cout<<"Celicius = "<<c;
}

    return 0;
}