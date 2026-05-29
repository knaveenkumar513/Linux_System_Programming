#include <iostream>
#include "file11.h"

using namespace std;


int main()
{
    Stack<int> stk_ints;
    
    stk_ints.push(10);
    stk_ints.push(20);
    stk_ints.push(30);
    stk_ints.push(40);
    stk_ints.push(50);

    stk_ints.displayStack();
    stk_ints.pop();
    stk_ints.displayStack();



    return 0;
}