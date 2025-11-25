#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

Node* buildTree() {
    int x;
    cin >> x;
    if (x == -1) return NULL;

    Node* root = new Node(x);
    root->left = buildTree();
    root->right = buildTree();
    return root;
}

bool isBSTUtil(Node* root, int minVal, int maxVal) {
    if (root == NULL) return true;
    if (root->data <= minVal || root->data >= maxVal) return false;
    return isBSTUtil(root->left, minVal, root->data) &&
           isBSTUtil(root->right, root->data, maxVal);
}

bool isBST(Node* root) {
    return isBSTUtil(root, -1000000, 1000000);
}

int main() {
    
    Node* root = buildTree();

    if (isBST(root))
        cout << "It is a BST";
    else
        cout << "Not a BST";

    return 0;
}
