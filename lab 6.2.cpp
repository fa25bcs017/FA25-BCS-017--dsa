#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* previous;

    Node(int value) : data(value), next(nullptr), previous(nullptr) {}
};

class Deque {
private:
    Node* frontNode;
    Node* rearNode;

public:
    Deque() : frontNode(nullptr), rearNode(nullptr) {}

    ~Deque() {
        while (!isEmpty()) {
            deleteFront();
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void insertFront(int value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->previous = newNode;
            frontNode = newNode;
        }

        cout << value << " inserted at the front.\n";
    }

    void insertRear(int value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->previous = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }

        cout << value << " inserted at the rear.\n";
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        Node* temp = frontNode;
        cout << temp->data << " removed from the front.\n";
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        } else {
            frontNode->previous = nullptr;
        }

        delete temp;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        Node* temp = rearNode;
        cout << temp->data << " removed from the rear.\n";
        rearNode = rearNode->previous;

        if (rearNode == nullptr) {
            frontNode = nullptr;
        } else {
            rearNode->next = nullptr;
        }

        delete temp;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        cout << "Deque (front to rear): ";
        Node* current = frontNode;
        while (current != nullptr) {
            cout << current->data << ' ';
            current = current->next;
        }
        cout << '\n';
    }

    void displayReverse() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        cout << "Deque (rear to front): ";
        Node* current = rearNode;
        while (current != nullptr) {
            cout << current->data << ' ';
            current = current->previous;
        }
        cout << '\n';
    }
};

int main() {
    Deque deque;
    int choice, value;

    do {
        cout << "\n1. Insert at front\n"
             << "2. Insert at rear\n"
             << "3. Delete from front\n"
             << "4. Delete from rear\n"
             << "5. Display front to rear\n"
             << "6. Display rear to front\n"
             << "0. Exit\n"
             << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                deque.insertFront(value);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> value;
                deque.insertRear(value);
                break;
            case 3:
                deque.deleteFront();
                break;
            case 4:
                deque.deleteRear();
                break;
            case 5:
                deque.display();
                break;
            case 6:
                deque.displayReverse();
                break;
            case 0:
                cout << "Goodbye.\n";
                break;
            default:
                cout << "Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
