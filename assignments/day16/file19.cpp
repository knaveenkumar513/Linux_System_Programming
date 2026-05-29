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

void insert(Node*& head, int val) {
    Node* n = new Node(val);
    if (!head) {
        head = n;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
    n->prev = temp;
}

Node* deleteKey(Node* head, int key) {
    Node* curr = head;

    while (curr) {
        if (curr->data == key) {
            Node* del = curr;

            if (curr->prev)
                curr->prev->next = curr->next;
            else
                head = curr->next;

            if (curr->next)
                curr->next->prev = curr->prev;

            curr = curr->next;
            delete del;
        } else {
            curr = curr->next;
        }
    }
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
    int n,x,key;

    cin>>n;
    for(int i=0;i<n;i++){
        cin>>x;
        insert(head,x);
    }

    cin>>key;

    head = deleteKey(head,key);
    display(head);
}