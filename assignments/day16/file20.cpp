#include <iostream>
#include <queue>
using namespace std;

// DLL Node (also used as Tree Node)
class Node {
public:
    int data;
    Node* prev; // will act as left
    Node* next; // will act as right

    Node(int val) {
        data = val;
        prev = next = NULL;
    }
};

// Insert into DLL
void insertDLL(Node*& head, int val) {
    Node* n = new Node(val);
    if (!head) {
        head = n;
        return;
    }

    Node* temp = head;
    while (temp->next)
        temp = temp->next;

    temp->next = n;
    n->prev = temp;
}

// Convert DLL to Binary Tree (Level Order)
Node* convertToBT(Node* head) {
    if (!head) return NULL;

    queue<Node*> q;

    Node* root = head;
    head = head->next;
    root->prev = root->next = NULL;

    q.push(root);

    while (head) {
        Node* parent = q.front();
        q.pop();

        // Left child
        Node* left = head;
        head = head->next;
        left->prev = left->next = NULL;
        parent->prev = left;
        q.push(left);

        // Right child
        if (head) {
            Node* right = head;
            head = head->next;
            right->prev = right->next = NULL;
            parent->next = right;
            q.push(right);
        }
    }

    return root;
}

// Level order traversal of tree
void levelOrder(Node* root) {
    if (!root) return;

    queue<Node*> q;
    q.push(root);

    cout << "Level Order Traversal:\n";

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        cout << temp->data << " ";

        if (temp->prev) q.push(temp->prev); // left
        if (temp->next) q.push(temp->next); // right
    }
}

// Main
int main() {
    Node* head = NULL;
    int n, val;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insertDLL(head, val);
    }

    Node* root = convertToBT(head);

    levelOrder(root);

    return 0;
}