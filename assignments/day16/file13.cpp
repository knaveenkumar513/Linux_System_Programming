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

// Merge two sorted lists
Node* mergeLists(Node* l1, Node* l2) {
    if (!l1) return l2;
    if (!l2) return l1;

    Node* result = NULL;

    if (l1->data < l2->data) {
        result = l1;
        result->next = mergeLists(l1->next, l2);
    } else {
        result = l2;
        result->next = mergeLists(l1, l2->next);
    }

    return result;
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
    Node *list1 = NULL, *list2 = NULL;

    int n1, n2, val;

    cout << "Enter number of elements in List 1: ";
    cin >> n1;
    cout << "Enter sorted elements:\n";
    for (int i = 0; i < n1; i++) {
        cin >> val;
        insert(list1, val);
    }

    cout << "Enter number of elements in List 2: ";
    cin >> n2;
    cout << "Enter sorted elements:\n";
    for (int i = 0; i < n2; i++) {
        cin >> val;
        insert(list2, val);
    }

    Node* merged = mergeLists(list1, list2);

    cout << "Merged Sorted List:\n";
    display(merged);

    return 0;
}