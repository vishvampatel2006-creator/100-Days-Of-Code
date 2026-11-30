#include <iostream>
using namespace std;

// Node structure for Singly Linked List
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

    // 1. Insert at Beginning - O(1)
    void insertAtHead(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
        cout << "Inserted " << val << " at head.\n";
    }

    // 2. Insert at End - O(n)
    void insertAtTail(int val) {
        Node* newNode = new Node(val);

        // Edge Case: List is empty
        if (head == nullptr) {
            head = newNode;
            cout << "List was empty. Inserted " << val << " as head.\n";
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
        cout << "Inserted " << val << " at tail.\n";
    }

    // 3. Delete First Occurrence by Value - O(n)
    void deleteByValue(int val) {
        // Edge Case 1: Empty list (Underflow check)
        if (head == nullptr) {
            cout << "Error: List is empty. Nothing to delete.\n";
            return;
        }

        // Edge Case 2: Target value is at the head node
        if (head->data == val) {
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            cout << "Deleted head node with value " << val << ".\n";
            return;
        }

        // General Case: Search for the node before target
        Node* temp = head;
        while (temp->next != nullptr && temp->next->data != val) {
            temp = temp->next;
        }

        // Edge Case 3: Value not found in list
        if (temp->next == nullptr) {
            cout << "Value " << val << " not found in the list.\n";
            return;
        }

        Node* toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete; // Prevent memory leak
        cout << "Deleted node with value " << val << ".\n";
    }

    // 4. Display List - O(n)
    void display() {
        if (head == nullptr) {
            cout << "List is empty: NULL\n";
            return;
        }

        Node* temp = head;
        cout << "Linked List: ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    // Destructor to free all allocated memory
    ~SinglyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

int main() {
    SinglyLinkedList list;

    // Testing edge cases on empty list
    list.display();
    list.deleteByValue(10);

    // Testing insertions
    list.insertAtTail(10);
    list.insertAtHead(5);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.display();

    // Testing deletions & edge cases
    list.deleteByValue(5);   // Delete head
    list.display();

    list.deleteByValue(20);  // Delete middle
    list.display();

    list.deleteByValue(99);  // Non-existent value
    list.display();

    return 0;
}