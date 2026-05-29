#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

// Insert at end
void insert(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == NULL) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

// Create loop (for testing)
void createLoop(Node* head, int pos) {
    if (pos == 0) return;

    Node* temp = head;
    Node* loopNode = NULL;
    int count = 1;

    while (temp->next != NULL) {
        if (count == pos)
            loopNode = temp;
        temp = temp->next;
        count++;
    }
    temp->next = loopNode; // create loop
}

// Detect and remove loop
void detectAndRemoveLoop(Node* head) {
    Node *slow = head, *fast = head;

    // Detect loop
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            cout << "Loop detected\n";

            // Move slow to head
            slow = head;

            // Special case: loop starts at head
            if (slow == fast) {
                while (fast->next != slow)
                    fast = fast->next;
            } else {
                while (slow->next != fast->next) {
                    slow = slow->next;
                    fast = fast->next;
                }
            }

            // Remove loop
            fast->next = NULL;
            cout << "Loop removed\n";
            return;
        }
    }

    cout << "No loop found\n";
}

// Display list
void display(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}

int main() {
    Node* head = NULL;
    int n, val, pos;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insert(head, val);
    }

    cout << "Enter position to create loop (0 for no loop): ";
    cin >> pos;

    createLoop(head, pos);

    detectAndRemoveLoop(head);

    cout << "Linked List after removing loop:\n";
    display(head);

    return 0;
}