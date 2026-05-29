#include<iostream>
using namespace std;
class Weapon{
    public:
    string name;
    Weapon(string n){
        name=n;
        cout<<"Weapon created:"<<name<<endl;
    }
    ~Weapon(){
        cout<<"Weapon destroyed: "<<name<<endl;
    }
    void useWeapon(){
        cout<<"Using Weapon: "<<name<<endl;
    }
};
class Ability{
    public:
    Ability(){
        cout<<"Ability created\n";
    }
    ~Ability(){
        cout<<"Ability destroyed"<<endl;
    }
    void power(){
        cout<<"special ability activated!"<<endl;
    }
};
class Character{
    protected:
    string name;
    public :
    Character(string n){
        name=n;
        cout<<"Character created"<<name<<endl;
        
    }
    ~Character(){
        cout<<"Character destroyed: "<<name<<endl;
    }
    void showName(){
        cout<<"Character: "<<name<<endl;
    }
};
class Warrior : public Character{
    private:
    Ability a;
    Weapon *w;
    public:
    Warrior(string n,Weapon *wp):
    Character(n){
        w=wp;
        cout<<"warrior created\n";
    }
    ~Warrior(){
        cout<<"Warror destroyed\n";
    }
    void action(){
        showName();
        a.power();
        w->useWeapon();
    }
};
int main(){
    Weapon sword("Dragon slayer");
    {
        Warrior w1("Arjun",&sword);
        w1.action();
    }
    return 0;
}