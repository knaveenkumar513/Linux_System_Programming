#include <iostream>
#include <fstream>   // for ifstream
#include <cstdlib>   // for exit()

using namespace std;

int main()
{
    ifstream in("test1.txt");

    if (!in)
    {
        cerr << "\nUnable to open the file\n";
        exit(EXIT_FAILURE);
    }

    string line = "";

    while (getline(in, line))
    {
        cout << line << endl;
    }

    in.close();
    return 0;
}