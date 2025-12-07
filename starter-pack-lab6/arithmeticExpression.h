#pragma once

#include <iostream>
#include <cstdlib>

using namespace std;
struct TreeNode{
    char key;
    TreeNode* left;
    TreeNode* right;
    TreeNode(char key):key(key),left(nullptr),right(nullptr){}
};

class arithmeticExpression{
  private:
    string infixExpression;
    TreeNode* root;

  public:
    arithmeticExpression(const string &);
    void buildTree();
    void infix() const;
    void prefix() const;
    void postfix() const;
    void visualizeTree(const string &);

 private:
    int priority(char) const;
    string infix_to_postfix();
    void infix(TreeNode *) const;
    void prefix(TreeNode *) const;
    void postfix(TreeNode *) const;
};
