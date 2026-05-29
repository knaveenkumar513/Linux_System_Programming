#pragma once
using namespace std;

class Array
{
private:
    int *arr;
    int size;

public:
    Array(int n);
    ~Array();
    void sortDescending();
    void getValues();
    void display();
    int getMin();
    int getSecondLargestDesc();
    int getMax();
 
};