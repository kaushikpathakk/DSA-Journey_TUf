#include <iostream>
#include <queue>
#include <algorithm>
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
    int maxWidth(Node* root) {
        if (!root) return 0;

        unsigned long long ans = 0;
        queue<pair<Node*, unsigned long long>> q;
        q.push({root, 0});

        while (!q.empty()) {
            int size = q.size();
            unsigned long long min_id = q.front().second;
            unsigned long long first = 0, last = 0;

            for (int i = 0; i < size; i++) {
                unsigned long long cur_id = q.front().second - min_id;
                Node* star = q.front().first;
                q.pop();

                if (i == 0) first = cur_id;
                if (i == size - 1) last = cur_id;

                if (star->left) q.push({star->left, cur_id * 2 + 1});
                if (star->right) q.push({star->right, cur_id * 2 + 2});
            }

            ans = max(ans, last - first + 1);
        }

        return (int)ans;
    }
};

int main() {
    Node* root = new Node(1);
    root->left = new Node(3);
    root->right = new Node(7);
    root->left->left = new Node(8);
    root->right->right = new Node(4);

    Solution sol;
    cout << sol.maxWidth(root) << "\n";

    return 0;
}