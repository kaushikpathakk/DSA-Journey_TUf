#include <iostream>
#include <queue>
using namespace std;

class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class Solution {
  public:
    void changeTree(Node* root) {
        if (root == nullptr) return;

        int child = 0;
        if (root->left) child += root->left->data;
        if (root->right) child += root->right->data;

        if (child >= root->data) {
            root->data = child;
        } else {
            if (root->left) root->left->data = root->data;
            if (root->right) root->right->data = root->data;
        }

        changeTree(root->left);
        changeTree(root->right);

        int tot = 0;
        if (root->left) tot += root->left->data;
        if (root->right) tot += root->right->data;
        if (root->left || root->right) root->data = tot;
    }
};

void printLevelOrder(Node* root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            Node* curr = q.front();
            q.pop();
            cout << curr->data << " ";
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << "\n";
    }
}

int main() {
    Node* root = new Node(50);
    root->left = new Node(7);
    root->right = new Node(2);
    root->left->left = new Node(3);
    root->left->right = new Node(5);
    root->right->left = new Node(1);
    root->right->right = new Node(30);

    Solution sol;
    sol.changeTree(root);

    printLevelOrder(root);

    return 0;
}