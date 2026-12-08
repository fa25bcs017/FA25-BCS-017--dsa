#include <iostream>
using namespace std;

// Structure of a singly linked list node
struct Node {
    int data;       // Stores the value of the node
    Node* next;     // Stores the address of the next node

    // Constructor: initializes a new node
    Node(int value) {
        data = value;       // Assign the given value to data
        next = NULL;        // Initially, the node points to nothing
    }
};

// Function to insert a new node at the end of the list
void insertEnd(Node*& head, int value) {
    // Create a new node with the given value
    Node* newNode = new Node(value);

    // If the list is empty, make the new node the head
    if (head == NULL) {
        head = newNode;
        return;             // Stop the function
    }

    // Start from the first node
    Node* temp = head;

    // Move forward until the last node is reached
    while (temp->next != NULL) {
        temp = temp->next;
    }

    // Connect the last node to the new node
    temp->next = newNode;
}

// Function to display all nodes in the linked list
void display(Node* head) {
    // Start from the first node
    Node* temp = head;

    // Visit every node until NULL is reached
    while (temp != NULL) {
        cout << temp->data << " -> ";  // Print the node's value
        temp = temp->next;             // Move to the next node
    }

    // Print NULL to indicate the end of the list
    cout << "NULL" << endl;
}

// Function to find the middle node using two pointers
Node* findMiddle(Node* head) {
    // An empty list has no middle node
    if (head == NULL) {
        return NULL;
    }

    // Slow pointer moves one step at a time
    Node* slow = head;

    // Fast pointer moves two steps at a time
    Node* fast = head;

    // Continue while the fast pointer can safely move
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;             // Move one node
        fast = fast->next->next;       // Move two nodes
    }

    // Slow points to the middle node
    // For an even number of nodes, it returns the second middle
    return slow;
}

// Function to detect a cycle using Floyd's algorithm
bool hasCycle(Node* head) {
    // Initialize both pointers at the head
    Node* slow = head;
    Node* fast = head;

    // Continue while the fast pointer can move two steps
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;             // Move slow one step
        fast = fast->next->next;       // Move fast two steps

        // If both pointers meet, a cycle exists
        if (slow == fast) {
            return true;
        }
    }

    // Fast reached the end, so no cycle exists
    return false;
}

// Function to create a cycle in the linked list
void createCycle(Node* head) {
    // A cycle cannot be created with fewer than two nodes
    if (head == NULL || head->next == NULL) {
        return;
    }

    // Start searching for the last node
    Node* last = head;

    // Move until the last node is found
    while (last->next != NULL) {
        last = last->next;
    }

    // Connect the last node to the second node
    // This creates a cycle in the list
    last->next = head->next;
}

// Function to detect and remove a cycle
void removeCycle(Node* head) {
    // Initialize slow and fast pointers
    Node* slow = head;
    Node* fast = head;

    // First, find where the pointers meet inside the cycle
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;             // Move one step
        fast = fast->next->next;       // Move two steps

        // If they meet, a cycle has been found
        if (slow == fast) {
            break;
        }
    }

    // If fast reached the end, no cycle exists
    if (fast == NULL || fast->next == NULL) {
        return;
    }

    // Move slow back to the head
    // Keep fast at the meeting point
    slow = head;

    // Move both pointers one step at a time
    // They will meet at the beginning of the cycle
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }

    // Store the starting node of the cycle
    Node* last = slow;

    // Find the last node inside the cycle
    while (last->next != slow) {
        last = last->next;
    }

    // Break the cycle by connecting the last node to NULL
    last->next = NULL;
}

// Function to delete all nodes and free allocated memory
void deleteList(Node* head) {
    // Continue until all nodes have been deleted
    while (head != NULL) {
        Node* temp = head;     // Save the current node's address
        head = head->next;     // Move to the next node
        delete temp;           // Free the current node's memory
    }
}

// Main function: program execution starts here
int main() {
    // Initially, the linked list is empty
    Node* head = NULL;

    // Array containing values for the linked list
    int values[] = {10, 20, 30, 40, 50, 60, 70};

    // Calculate the total number of array elements
    int n = sizeof(values) / sizeof(values[0]);

    // Insert each array value into the linked list
    for (int i = 0; i < n; i++) {
        insertEnd(head, values[i]);
    }

    // Display the original linked list
    cout << "Original linked list:" << endl;
    display(head);

    // Part A: Find and display the middle node
    Node* middle = findMiddle(head);

    if (middle != NULL) {
        cout << "Middle node: " << middle->data << endl;
    } else {
        cout << "The list is empty." << endl;
    }

    // Part B: Check whether the original list has a cycle
    cout << "\nCycle in normal list: ";

    if (hasCycle(head)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    // Create a cycle by connecting the last node to the second
    createCycle(head);

    // Check whether the cycle was successfully created
    cout << "Cycle after linking last node to an earlier node: ";

    if (hasCycle(head)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    // Remove the cycle so the list becomes normal again
    removeCycle(head);

    // Confirm that the cycle has been removed
    cout << "Cycle after removal: ";

    if (hasCycle(head)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    // Delete all nodes to prevent a memory leak
    deleteList(head);

    // Set head to NULL after deleting the list
    head = NULL;

    // Return 0 to indicate successful program execution
    return 0;
