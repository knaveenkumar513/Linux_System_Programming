#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

class Student {
    int id;
    string name;
    float marks;

public:
    // Constructor
    Student(int id, string name, float marks) {
        this->id = id;
        this->name = name;
        this->marks = marks;
    }

    // Function to write data to file
    void writeToFile(ofstream &fout) {
        fout << id << " " << name << " " << marks << endl;
    }

    // Function to display
    void dispStudent() {
        cout << "\nStudent details\n";
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Marks: " << marks << endl;
    }
};

int main() {

    // Correct object creation
    Student s1(101, "abc", 65.5);
    Student s2(102, "abc2", 75.5);
    Student s3(103, "abc3", 85.5);

    // Writing to file
    ofstream fout("stdrecs.txt");
    s1.writeToFile(fout);
    s2.writeToFile(fout);
    s3.writeToFile(fout);
    fout.close();

    // Reading file
    ifstream fin("stdrecs.txt");
    if (!fin) {
        cerr << "\nUnable to open the file" << endl;
        exit(EXIT_FAILURE);
    }

    cout << "\nData from file:\n";
    string name;
    int id;
    float marks;

    while (fin >> id >> name >> marks) {
        cout << "ID: " << id << " Name: " << name << " Marks: " << marks << endl;
    }

    fin.close();

    return 0;
}