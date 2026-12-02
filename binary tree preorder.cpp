#include <iostream>
using namespace std;

struct Node {
    string folder;
    Node *left, *right;
};

Node* createNode(string name) {
    Node* newNode = new Node;
    newNode->folder = name;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Preorder Traversal
void preorder(Node* root) {
    if (root == NULL)
        return;

    cout << root->folder << endl;
    preorder(root->left);
    preorder(root->right);
}

// Search Folder
bool search(Node* root, string key) {
    if (root == NULL)
        return false;

    if (root->folder == key)
        return true;

    return search(root->left, key) ||
           search(root->right, key);
}

int main() {
    Node* root = createNode("MainFolder");

    root->left = createNode("Documents");
    root->right = createNode("Pictures");

    root->left->left = createNode("Projects");
    root->left->right = createNode("Notes");

    root->right->left = createNode("Photos");

    cout << "Folder Structure:\n";
    preorder(root);

    string key;
    cout << "\nEnter folder to search: ";
    cin >> key;

    if (search(root, key))
        cout << "Folder Found!";
    else
        cout << "Folder Not Found!";

    return 0;
} 
