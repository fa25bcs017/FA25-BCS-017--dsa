
#include <iostream>
using namespace std;

// Structure of a tree node
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

// Insert node into BST
Node* insert(Node* root, int value) {
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }

    return root;
}

// Find minimum node in right subtree
Node* findMin(Node* root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// Delete a node from BST
Node* deleteNode(Node* root, int value) {
    // If tree is empty or value not found
    if (root == nullptr) {
        return root;
    }

    // Search in left subtree
    if (value < root->data) {
        root->left = deleteNode(root->left, value);
    }

    // Search in right subtree
    else if (value > root->data) {
        root->right = deleteNode(root->right, value);
    }

    // Node found
    else {

        // CASE 1: Node has no child
        if (root->left == nullptr &&
            root->right == nullptr) {
            delete root;
            return nullptr;
        }

        // CASE 2: Node has only right child
        else if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // CASE 2: Node has only left child
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // CASE 3: Node has both children
        else {
            // Find smallest value in right subtree
            Node* temp = findMin(root->right);

            // Replace current node value
            root->data = temp->data;

            // Delete successor node
            root->right = deleteNode(root->right,
                                     temp->data);
        }
    }

    return root;
}

// Display BST in In Order
void inOrder(Node* root) {
    if (root == nullptr)
        return;

    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}

int main() {
    Node* root = nullptr;
    int n, value, key;

    cout << "Enter number of nodes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter value: ";
        cin >> value;
        root = insert(root, value);
    }

    cout << "\nOriginal BST: ";
    inOrder(root);

    cout << "\nEnter value to delete: ";
    cin >> key;

    root = deleteNode(root, key);

    cout << "\nBST after deletion: ";
    inOrder(root);

    return 0;
}

