#include <iostream>
#include "Array.h"

using namespace std;

Array::Array(int n)
{
    size = n;
    arr = new int[size];
}

Array::~Array()
{
    delete[] arr;
}

void Array::getValues()
{
    cout << "Enter " << size << " elements:\n";
    for(int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }
}

void Array::display()
{
    cout << "\nArray elements:\n";
    for(int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}


int Array::getMax()
{
    int max = arr[0];
    for(int i = 1; i < size; i++)
    {
        if(arr[i] > max)
            max = arr[i];
    }
    return max;
}

int Array::getMin()
{
    int min = arr[0];

    for(int i = 1; i < size; i++)
    {
        if(arr[i] < min)
            min = arr[i];
    }

    return min;
}
int Array::getSecondLargestDesc()
{
    sortDescending(); 

    if(size < 2)
        return -1;

    return arr[1];
}


  
void Array::sortDescending()
{
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < size - 1 - i; j++)
        {
            if(arr[j] < arr[j + 1])  // reverse condition
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

