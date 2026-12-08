#include<iostream>

using namespace std ;
class Node{
  public:
  int data ;
  Node* left;
  Node* right ;
  Node(int val){
   data = val;
   left = nullptr;
   right = nullptr;
  }
};
class Solution{
  public :
  int countNodes( Node* root){
    if(root == NULL) return 0;
    int lh = FindHLeft(root);
    int rh = FindHRight(root);
    if( lh == rh) return (1<<lh) -1;
    return 1 + countNodes(root->left) + countNodes(root->right); 
  }
  int FindHLeft( Node* root){
  int hgt = 0;
  while(root){
    hgt++;
    root = root->left;
  }
  return hgt;
  }
  int FindHRight(Node* root){
  int hgt = 0;
  while( root){
    hgt++;
    root = root->right;
  }
  return hgt;
  }
};
int main(){
  Node* root=  new Node(1);
  root->left = new Node(2);
  root->right = new Node(3);
  root->left->right = new Node(4);
  Solution sol;
  int ans = sol.countNodes(root);
  cout<<ans;
  return 0;
}