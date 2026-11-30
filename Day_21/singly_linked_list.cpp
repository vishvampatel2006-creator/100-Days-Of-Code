#include <iostream>
using namespace std;

// Node structure define karna
struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() {
        head = nullptr;
    }

    // 1. Shuruat mein node insert karna - O(1)
    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    // 2. Aakhir mein node insert karna - O(n)
    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    // 3. Specific value wala node delete karna - O(n)
    void deleteByValue(int val) {
        if (head == nullptr) {
            cout << "List empty hai!" << endl;
            return;
        }

        // Agar head hi delete karna ho
        if (head->data == val) {
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr && temp->next->data != val) {
            temp = temp->next;
        }

        if (temp->next == nullptr) {
            cout << "Value " << val << " list mein nahi mili." << endl;
            return;
        }

        Node* toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete;
    }

    // 4. Puri list print karna - O(n)
    void display() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    SinglyLinkedList list;

    list.insertAtEnd(10);
    list.insertAtEnd(20);
    list.insertAtBeginning(5);
    list.insertAtEnd(30);

    cout << "Initial Linked List: ";
    list.display(); // Output: 5 -> 10 -> 20 -> 30 -> NULL

    list.deleteByValue(20);
    cout << "After deleting 20: ";
    list.display(); // Output: 5 -> 10 -> 30 -> NULL

    return 0;
}