#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) : data(value), next(nullptr) {}
};

class Queue {
private:
    Node* frontNode;
    Node* rearNode;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr) {}

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void enqueue(int value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        cout << value << " added to the queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        Node* temp = frontNode;
        cout << temp->data << " removed from the queue.\n";
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }

        delete temp;
    }

    void peek() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
        } else {
            cout << "Front value: " << frontNode->data << '\n';
        }
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Queue (front to rear): ";
        Node* current = frontNode;
        while (current != nullptr) {
            cout << current->data << ' ';
            current = current->next;
        }
        cout << '\n';
    }
};

int main() {
    Queue queue;
    int choice, value;

    do {
        cout << "\n1. Enqueue\n"
             << "2. Dequeue\n"
             << "3. Peek at front\n"
             << "4. Display queue\n"
             << "0. Exit\n"
             << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                queue.enqueue(value);
                break;
            case 2:
                queue.dequeue();
                break;
            case 3:
                queue.peek();
                break;
            case 4:
                queue.display();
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
