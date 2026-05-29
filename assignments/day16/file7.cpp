#include <iostream>
using namespace std;

class Node {
public:
    int data;
    int priority;
    Node* next;

    Node(int d, int p) {
        data = d;
        priority = p;
        next = NULL;
    }
};

class PriorityQueue {
    Node* front;

public:
    PriorityQueue() {
        front = NULL;
    }

    void enqueue(int d, int p) {
        Node* newNode = new Node(d, p);

        // If queue is empty OR new node has higher priority than front
        if (front == NULL || p > front->priority) {
            newNode->next = front;
            front = newNode;
        } else {
            Node* temp = front;

            // Find correct position
            while (temp->next != NULL && temp->next->priority >= p) {
                temp = temp->next;
            }

            newNode->next = temp->next;
            temp->next = newNode;
        }

        cout << "Inserted: " << d << " with priority " << p << endl;
    }

    void dequeue() {
        if (front == NULL) {
            cout << "Queue Underflow\n";
            return;
        }

        Node* temp = front;
        cout << "Deleted: " << temp->data << endl;
        front = front->next;
        delete temp;
    }

    void display() {
        if (front == NULL) {
            cout << "Queue is empty\n";
            return;
        }

        Node* temp = front;
        cout << "Queue elements (data, priority):\n";

        while (temp != NULL) {
            cout << "(" << temp->data << ", " << temp->priority << ") -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    PriorityQueue pq;
    int choice, val, pri;

    do {
        cout << "\n1.Enqueue\n2.Dequeue\n3.Display\n4.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value and priority: ";
            cin >> val >> pri;
            pq.enqueue(val, pri);
            break;

        case 2:
            pq.dequeue();
            break;

        case 3:
            pq.display();
            break;

        case 4:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 4);

    return 0;
}