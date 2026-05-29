#include <iostream>
#include <cstdlib>
#include "Array.h"

using namespace std;

int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        cout << "Usage: ./a.out n\n";
        return 1;
    }

    int n = atoi(argv[1]);

    Array arr(n);

    arr.getValues();
    arr.display();

    cout << "\nMaximum element: " << arr.getMax() << endl;
    cout << "Minimum element: " << arr.getMin() << endl;
  
    arr.sortDescending();

    cout << "\nAfter descending sort:\n";
    arr.display();
    cout << "\nAfter descending sort:\n";
arr.sortDescending();
arr.display();

cout << "\nSecond largest element (desc method): "<< arr.getSecondLargestDesc() << endl;
return 0;
}