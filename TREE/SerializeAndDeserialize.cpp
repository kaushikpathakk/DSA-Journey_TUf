#include <iostream>
#include <vector>
#include <queue>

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
    vector<int> Serialise(Node* root) {
        if (!root) return {};

        vector<int> ans;
        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();

            if (curr == nullptr) {
                ans.push_back(-1);
                continue;
            }

            ans.push_back(curr->data);
            q.push(curr->left);
            q.push(curr->right);
        }
        return ans;
    }

    Node* Deserialise(vector<int>& arr) {
        if (arr.empty() || arr[0] == -1) return nullptr;

        queue<Node*> q;
        Node* root = new Node(arr[0]);
        q.push(root);

        int i = 1;
        while (!q.empty() && i < arr.size()) {
            Node* star = q.front();
            q.pop();

            if (arr[i] != -1) {
                star->left = new Node(arr[i]);
                q.push(star->left);
            }
            i++;

            if (i < arr.size() && arr[i] != -1) {
                star->right = new Node(arr[i]);
                q.push(star->right);
            }
            i++;
        }
        return root;
    }
};

void printInorder(Node* root) {
    if (!root) return;
    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->right->left = new Node(4);
    root->right->right = new Node(5);

    Solution sol;
    vector<int> serialized = sol.Serialise(root);

    cout << "Serialized: ";
    for (int x : serialized) cout << x << " ";
    cout << "\n";

    Node* newRoot = sol.Deserialise(serialized);
    cout << "Inorder after Deserialise: ";
    printInorder(newRoot);
    cout << "\n";

    return 0;
}