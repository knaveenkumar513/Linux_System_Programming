#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* random;

    Node(int val) {
        data = val;
        next = NULL;
        random = NULL;
    }
};

// Insert at end
void insert(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
}

// Set random pointers using index
void setRandom(Node* head, int arr[], int n) {
    Node* nodes[100];
    Node* temp = head;
    int i = 0;

    while (temp) {
        nodes[i++] = temp;
        temp = temp->next;
    }

    for (int i = 0; i < n; i++) {
        if (arr[i] != -1)
            nodes[i]->random = nodes[arr[i]];
    }
}

// Clone linked list
Node* cloneList(Node* head) {
    if (!head) return NULL;

    Node* curr = head;

    // Step 1: Insert clone nodes
    while (curr) {
        Node* next = curr->next;
        Node* copy = new Node(curr->data);
        curr->next = copy;
        copy->next = next;
        curr = next;
    }

    // Step 2: Set random pointers
    curr = head;
    while (curr) {
        if (curr->random)
            curr->next->random = curr->random->next;
        curr = curr->next->next;
    }

    // Step 3: Separate lists
    curr = head;
    Node* newHead = head->next;

    while (curr) {
        Node* copy = curr->next;
        curr->next = copy->next;

        if (copy->next)
            copy->next = copy->next->next;

        curr = curr->next;
    }

    return newHead;
}

// Display list (data + random)
void display(Node* head) {
    Node* temp = head;
    while (temp) {
        cout << "Data: " << temp->data;
        if (temp->random)
            cout << " | Random: " << temp->random->data;
        else
            cout << " | Random: NULL";
        cout << endl;
        temp = temp->next;
    }
}

int main() {
    Node* head = NULL;
    int n, val;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insert(head, val);
    }

    int randIndex[100];
    cout << "Enter random pointer indices (-1 for NULL):\n";
    for (int i = 0; i < n; i++) {
        cin >> randIndex[i];
    }

    setRandom(head, randIndex, n);

    Node* cloned = cloneList(head);

    cout << "\nOriginal List:\n";
    display(head);

    cout << "\nCloned List:\n";
    display(cloned);

    return 0;
}