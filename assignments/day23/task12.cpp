#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {
    // Create map: name -> grade
    map<string, char> studentGrades;

    // Insert data
    studentGrades["Alice"] = 'A';
    studentGrades["Bob"] = 'B';
    studentGrades["Charlie"] = 'A';
    studentGrades["David"] = 'C';

    // Print contents
    cout << "Student Grades:\n";
    for (auto pair : studentGrades) {
        cout << pair.first << " -> " << pair.second << endl;
    }

    return 0;
}