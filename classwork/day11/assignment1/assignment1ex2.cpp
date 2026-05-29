#include<iostream>
#include<cstdlib>
using namespace std;
int main(){
    int n;
    cout<<"Enter a number"<<endl;
    cin>>n;
    cout<<"Guess the number between 1 and 100"<<endl;
    while(true){
        int guess;
        cin>>guess;
        if(guess==n){
            cout<<"You guessed correct"<<endl;
            break;
        }
        else if(guess>n){
            cout<<"You guessed higher"<<endl;

        }
        else{
            cout<<"You guessed lower"<<endl;
        }
    }
        return 0;
}