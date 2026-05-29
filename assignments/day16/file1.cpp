#include <stdio.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

// Push
void push(char c) {
    if (top < MAX - 1) {
        stack[++top] = c;
    }
}

// Pop
char pop() {
    if (top >= 0) {
        return stack[top--];
    }
    return '\0';
}

// Check matching pair
int isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int isBalanced(char exp[]) {
    int i;
    char ch;

    int inSingleQuote = 0;
    int inDoubleQuote = 0;

    for (i = 0; exp[i] != '\0'; i++) {
        ch = exp[i];

        // Handle quotes
        if (ch == '\'' && !inDoubleQuote) {
            inSingleQuote = !inSingleQuote;
            continue;
        }
        if (ch == '"' && !inSingleQuote) {
            inDoubleQuote = !inDoubleQuote;
            continue;
        }

        // Ignore everything inside quotes
        if (inSingleQuote || inDoubleQuote)
            continue;

        // Opening brackets
        if (ch == '(' || ch == '{' || ch == '[') {
            push(ch);
        }
        // Closing brackets
        else if (ch == ')' || ch == '}' || ch == ']') {
            char popped = pop();
            if (!isMatching(popped, ch)) {
                return 0;
            }
        }
    }

    return top == -1;
}

int main() {
    char exp[MAX];

    printf("Enter expression: ");
    fgets(exp, MAX, stdin);

    if (isBalanced(exp))
        printf("Balanced Expression\n");
    else
        printf("Not Balanced Expression\n");

    return 0;
}