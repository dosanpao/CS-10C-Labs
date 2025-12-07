#include <iostream>
#include <sstream>
#include <stack>
#include <fstream>

#include "arithmeticExpression.h"

using namespace std;

arithmeticExpression::arithmeticExpression(const string& expression) // Constructor
  : infixExpression(expression),
    root(nullptr)
{
}

void arithmeticExpression::buildTree() { // Builds tree from infix expression and sets root
    string postFixExpression = infix_to_postfix(); // Converts infix to to postfix
    stack<TreeNode*> expressionStack;

    for(unsigned i = 0; i < postFixExpression.size(); i++) {
        if (postFixExpression.at(i) == ' ') { // Ignore whitespace
            continue;
        }
        TreeNode* newNode = new TreeNode(postFixExpression.at(i)); // Creating current node to push to the stack
        expressionStack.push(newNode);
        // If we just pushed an operator
        if (priority(postFixExpression.at(i)) != 0) { // Create subtree from the two integer keys and one operation key and push onto the stack
            TreeNode* parentNode = expressionStack.top(); // Create subtree parent

            expressionStack.pop();
            parentNode->right = expressionStack.top(); // Setting right child
            expressionStack.pop();
            parentNode->left = expressionStack.top(); // Setting left child
            expressionStack.pop();

            expressionStack.push(parentNode); // Pushing final parent node into the stack
        }
    }
    root = expressionStack.top(); // Sets root to only node in the stack
}

void arithmeticExpression::infix() const { // Helper that calls recursive infix function
    infix(root);
}

void arithmeticExpression::prefix() const { // Helper that calls recursive prefix function
    prefix(root);
}

void arithmeticExpression::postfix() const { // Helper function that calls recursive postfix function
    postfix(root);
}

int arithmeticExpression::priority(char op) const { // Returns an integer representing the priority of a given operator
    int priority = 0;
    if (op == '('){
        priority =  3;
    }
    else if (op == '*' || op == '/') {
        priority = 2;
    }
    else if (op == '+' || op == '-') {
        priority = 1;
    }
    return priority;
}

string arithmeticExpression::infix_to_postfix() { // Helper function that returns the postifix equivalent of a given infix expression
    stack<char> s;
    ostringstream oss;
    char c;
    for(unsigned i = 0; i< infixExpression.size();++i) {
        c = infixExpression.at(i);
        if (c == ' ') { // Ignore whitespace
            continue;
        }
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') { //c is an operator
            if ( c == '(') {
                s.push(c);
            }
            else if (c == ')') { 
                while(s.top() != '(') {
                    oss << s.top();
                    s.pop();
                }
                s.pop();
            }
            else{
                while(!s.empty() && priority(c) <= priority(s.top())) {
                    if (s.top() == '(') {
                        break;
                    }
                    oss << s.top();
                    s.pop();
                }
                s.push(c);
            }
        }
        else{ //c is an operand
            oss << c;
        }
    }
    while(!s.empty()) {
        oss << s.top();
        s.pop();
    }
    return oss.str();
}

// Recursive private helper functions here:
void arithmeticExpression::infix(TreeNode *currNode) const { // Recursively performs inorder traversal of tree and prints the keys with parethesis
    if (currNode == nullptr) {
        return;
    }
    if (currNode->left != nullptr || currNode->right != nullptr) {
        cout << "(";
    }
    infix(currNode->left);
    cout << currNode->key;
    infix(currNode->right);
    if (currNode->left != nullptr || currNode->right != nullptr) {
        cout << ")";
    }
}

void arithmeticExpression::prefix(TreeNode *currNode) const { // Recursively performs preorder traversal of tree and prints the keys
    if (currNode == nullptr) {
        return;
    }
    cout << currNode->key;
    prefix(currNode->left);
    prefix(currNode->right);
}

void arithmeticExpression::postfix(TreeNode *currNode) const { // REcursively performs postorder traversal of tree and prints the keys
    if (currNode == nullptr) {
        return;
    }
    postfix(currNode->left);
    postfix(currNode->right);
    cout << currNode->key;
}