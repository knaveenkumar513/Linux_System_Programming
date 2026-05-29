#include <iostream>
#include <fstream>
using namespace std;

// Function to write into file
void writeFile()
{
    ofstream fout("sample.txt");

    if (!fout)
    {
        cout << "Error creating file!" << endl;
        return;
    }

    fout << "Hello, this is line 1." << endl;
    fout << "This is line 2." << endl;
    fout << "File handling in C++ is easy!" << endl;

    fout.close();
    cout << "Data written to file successfully.\n";
}

// Function to read from file
void readFile()
{
    ifstream fin("sample.txt");

    if (!fin)
    {
        cout << "Error opening file!" << endl;
        return;
    }

    string line;
    cout << "\nReading from file:\n";

    while (getline(fin, line))
    {
        cout << line << endl;
    }

    fin.close();
}

int main()
{
    writeFile();  // create and write file
    readFile();   // read and display file

    return 0;
}