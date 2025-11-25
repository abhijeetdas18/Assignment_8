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

Node* insertBST(Node* root, int val) {
    if (root == NULL) return new Node(val);
    if (val < root->data) root->left = insertBST(root->left, val);
    else root->right = insertBST(root->right, val);
    return root;
}

Node* searchRec(Node* root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return searchRec(root->left, key);
    return searchRec(root->right, key);
}

Node* searchNonRec(Node* root, int key) {
    while (root != NULL) {
        if (root->data == key) return root;
        if (key < root->data) root = root->left;
        else root = root->right;
    }
    return NULL;
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* findMax(Node* root) {
    while (root && root->right) root = root->right;
    return root;
}

Node* inorderSuccessor(Node* root, int key) {
    Node* curr = searchNonRec(root, key);
    if (curr == NULL) return NULL;

    if (curr->right) return findMin(curr->right);

    Node* succ = NULL;
    Node* ancestor = root;
    while (ancestor != curr) {
        if (curr->data < ancestor->data) {
            succ = ancestor;
            ancestor = ancestor->left;
        } else {
            ancestor = ancestor->right;
        }
    }
    return succ;
}

Node* inorderPredecessor(Node* root, int key) {
    Node* curr = searchNonRec(root, key);
    if (curr == NULL) return NULL;

    if (curr->left) return findMax(curr->left);

    Node* pred = NULL;
    Node* ancestor = root;
    while (ancestor != curr) {
        if (curr->data > ancestor->data) {
            pred = ancestor;
            ancestor = ancestor->right;
        } else {
            ancestor = ancestor->left;
        }
    }
    return pred;
}

int main() {
    Node* root = NULL;

    int a[] = {50, 30, 70, 20, 40, 60, 80};
    for (int x : a) root = insertBST(root, x);

    Node* s1 = searchRec(root, 40);
    Node* s2 = searchNonRec(root, 40);

    cout << "Min: " << findMin(root)->data << endl;
    cout << "Max: " << findMax(root)->data << endl;

    Node* succ = inorderSuccessor(root, 40);
    if (succ) cout << "Successor of 40: " << succ->data << endl;
    else cout << "No successor\n";

    Node* pred = inorderPredecessor(root, 40);
    if (pred) cout << "Predecessor of 40: " << pred->data << endl;
    else cout << "No predecessor\n";

    return 0;
}
