#include <iostream>
#include <vector>

using namespace std;

class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

class Solution {
  public:
    vector<int> MorrisTraversalInorder(Node* root) {
        vector<int> inorder;
        Node* curr = root;

        while (curr != nullptr) {
            if (curr->left == nullptr) { // Fixed: == instead of !=
                inorder.push_back(curr->data);
                curr = curr->right;
            } else {
                Node* prev = curr->left;
                while (prev->right != nullptr && prev->right != curr) {
                    prev = prev->right;
                }

                if (prev->right == nullptr) {
                    // Thread making
                    prev->right = curr;
                    curr = curr->left;
                } else {
                    // Thread removing
                    prev->right = nullptr;
                    inorder.push_back(curr->data);
                    curr = curr->right;
                }
            }
        }
        return inorder;
    }
};

int main() {
    /*
            1
           / \
          2   3
         / \
        4   5
    */
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    Solution sol;
    vector<int> result = sol.MorrisTraversalInorder(root);

    cout << "Morris Inorder Traversal: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << "\n";

    return 0;
}