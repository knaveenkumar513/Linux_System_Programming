#include <iostream>
#include <algorithm>
#include <cstring>

using namespace std;

bool Comp(const char m1[], const char m2[])
{
    return strcmp(m1, m2) < 0;  // ascending order
}

int main()
{
    char names[][20] = {"abc", "def", "bcd", "efg", "bcc"};

    sort(names, names + 5, Comp);

    for(int i = 0; i < 5; i++)
    {
        cout << names[i] << endl;
    }

    return 0;
}