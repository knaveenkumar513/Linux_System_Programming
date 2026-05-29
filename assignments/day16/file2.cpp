#include <stdio.h>
#include <string.h>

#define MAX 100

char undoStack[MAX][100];
char redoStack[MAX][100];

int uTop = -1;
int rTop = -1;

char text[100] = "";

// push to undo stack
void pushUndo(char str[]) {
    uTop++;
    strcpy(undoStack[uTop], str);
}

// push to redo stack
void pushRedo(char str[]) {
    rTop++;
    strcpy(redoStack[rTop], str);
}

// clear redo stack
void clearRedo() {
    rTop = -1;
}

// WRITE operation
void writeText(char str[]) {
    strcat(text, str);
    pushUndo(text);
    clearRedo();
}

// UNDO
void undo() {
    if (uTop >= 0) {
        pushRedo(undoStack[uTop]);
        uTop--;

        if (uTop >= 0)
            strcpy(text, undoStack[uTop]);
        else
            strcpy(text, "");
    } else {
        printf("Nothing to undo\n");
    }
}

// REDO
void redo() {
    if (rTop >= 0) {
        strcpy(text, redoStack[rTop]);
        pushUndo(text);
        rTop--;
    } else {
        printf("Nothing to redo\n");
    }
}

int main() {
    writeText("A");
    writeText("B");

    printf("Text: %s\n", text);  // AB

    undo();
    printf("After Undo: %s\n", text);  // A

    redo();
    printf("After Redo: %s\n", text);  // AB

    return 0;
}