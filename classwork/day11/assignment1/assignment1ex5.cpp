#include<iostream>
using namespace std;
int main(){
    int choice;
    float balance=1000,amount;
    do{
        cout<<"Enter Choice: "<<endl;
        cout<<"1. Check Balance: "<<endl;
        cout<<"2. Deposit: "<<endl;
        cout<<"3. Withdraw: "<<endl;
        cout<<"4. Exit: "<<endl;
        cin>>choice;
        switch(choice){
            case 1:
            cout<<"The Balance amount is: "<<balance<<endl;
            break;
            case 2:
            cout<<"Enter amount to be deposit: "<<endl;
            cin>>amount;
            balance=balance+amount;
            cout<<"The amount deposited is: "<<amount<<endl;
            break;
            case 3:
            cout<<"Enter the amount to Withdrawn:"<<endl;
            cin>>amount;
            if(amount<=balance){
                balance=balance-amount;
                cout<<"The amount withdrawn is:"<<endl;
            }
            else{
                cout<<"THe balance is insufficient"<<endl;
            }
            break;
        }
            
        }while(choice!=4);
  return 0;
}