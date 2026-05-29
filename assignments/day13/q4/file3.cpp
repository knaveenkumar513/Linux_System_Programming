#include <iostream>
#include <cstring>
using namespace std;

int main() {
    char str[200];
    cin.getline(str, 200);

    char words[50][50];
    int freq[50] = {0};
    int wordCount = 0;

    char *token = strtok(str, " ,.-");
    while(token != NULL) {
        bool found = false;
        for(int i = 0; i < wordCount; i++) {
            if(strcmp(words[i], token) == 0) {
                freq[i]++;
                found = true;
                break;
            }
        }
        if(!found) {
            strcpy(words[wordCount], token);
            freq[wordCount]++;
            wordCount++;
        }
        token = strtok(NULL, " ,.-");
    }

    for(int i = 0; i < wordCount; i++) {
        cout << words[i] << " = " << freq[i] << endl;
    }
    return 0;
}