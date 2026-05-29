#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* prev;
    Node* next;

    Node(int val) {
        data = val;
        prev = next = NULL;
    }
};

Node* insertSorted(Node* head, int val) {
    Node* n = new Node(val);

    if (!head) return n;

    if (val < head->data) {
        n->next = head;
        head->prev = n;
        return n;
    }

    Node* temp = head;

    while (temp->next && temp->next->data < val)
        temp = temp->next;

    n->next = temp->next;

    if (temp->next)
        temp->next->prev = n;

    temp->next = n;
    n->prev = temp;

    return head;
}

void display(Node* head) {
    while (head) {
        cout << head->data << " <-> ";
        head = head->next;
    }
    cout << "NULL\n";
}

int main() {
    Node* head = NULL;
    int n,x;
    cin>>n;

    for(int i=0;i<n;i++){
        cin>>x;
        head = insertSorted(head,x);
    }

    display(head);
}