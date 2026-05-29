#include <iostream>
#include <unordered_map>
using namespace std;

class Node {
public:
    int key, value;
    Node *prev, *next;

    Node(int k, int v) {
        key = k;
        value = v;
        prev = next = NULL;
    }
};

class LRUCache {
    int cap;
    unordered_map<int, Node*> mp;
    Node *head, *tail;

public:
    LRUCache(int capacity) {
        cap = capacity;
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insert(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) {
            return -1;
        }

        Node* node = mp[key];
        remove(node);
        insert(node);
        return node->value;
    }

    void put(int key, int value) {
        if (mp.find(key) != mp.end()) {
            remove(mp[key]);
            delete mp[key];
        }

        Node* node = new Node(key, value);
        insert(node);
        mp[key] = node;

        if (mp.size() > cap) {
            Node* lru = tail->prev;
            remove(lru);
            mp.erase(lru->key);
            delete lru;
        }
    }

    void display() {
        Node* temp = head->next;
        cout << "Cache (MRU -> LRU): ";
        while (temp != tail) {
            cout << "[" << temp->key << ":" << temp->value << "] ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    int capacity;
    cout << "Enter cache capacity: ";
    cin >> capacity;

    LRUCache cache(capacity);

    int choice, key, value;

    do {
        cout << "\n--- LRU Cache Menu ---\n";
        cout << "1. Put (key, value)\n";
        cout << "2. Get (key)\n";
        cout << "3. Display\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key and value: ";
                cin >> key >> value;
                cache.put(key, value);
                break;

            case 2:
                cout << "Enter key: ";
                cin >> key;
                value = cache.get(key);
                if (value == -1)
                    cout << "Key not found\n";
                else
                    cout << "Value: " << value << endl;
                break;

            case 3:
                cache.display();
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