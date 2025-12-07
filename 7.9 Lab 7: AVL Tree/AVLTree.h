#pragma once
#include "Node.h"

class AVLTree {
    public:
        AVLTree() : root(nullptr) {}
        ~AVLTree();
        AVLTree(const AVLTree& cpy);
        AVLTree& operator=(const AVLTree& cpy);
        void insert(const string& newString);
        int balanceFactor(Node* curr) const;
        void printBalanceFactors();
    private:
        Node* root; 
        // private helpers
        Node* copyHelper(Node* copyNode) const;
        Node* findUnbalancedNode(Node* curr);
        void rotate(Node* curr);
        Node* rotateLeft(Node* curr);
        Node* rotateRight(Node* curr);
        void printBalanceFactors(Node* curr);
        void updateHeight(Node* curr);
        void setChild(Node* parent, string whichChild, Node* child);
};