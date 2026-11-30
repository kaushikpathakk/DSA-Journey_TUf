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
        left = nullptr;
        right = nullptr;
    }
};

class Solution {
  public: 
    void recurrsion(Node* root, int level, vector<int>& res) {
        if (root == nullptr) return; 

        if (level == res.size()) res.push_back(root->data);

        recurrsion(root->right, level + 1, res);
        recurrsion(root->left, level + 1, res); 
    }

    vector<int> RightView(Node* root) {
        vector<int> res;
        recurrsion(root, 0, res);
        return res;
    }
};

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->right = new Node(5);

    Solution sol;
    vector<int> ans = sol.RightView(root);

    for (int val : ans) cout << val << " ";
    return 0;
}