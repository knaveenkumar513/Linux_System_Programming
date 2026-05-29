#include<iostream>
using namespace std;
int main(){
    float sellingprice,profit,costprice;
    cout<<"The Selling Price is : "<<endl;
    cin>>sellingprice;
    cout<<"The Profit is: "<<endl;
    cin>>profit;
    costprice=sellingprice-profit;
    cout<<"The CostPrice is : "<<costprice<<endl;
    return 0;
}