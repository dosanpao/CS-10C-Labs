#ifndef __BSTREE_H__
#define __BSTREE_H__
#include "Node.h"
#include <iostream>

class BSTree {
    private:
        Node *root;
        Node* findPred(Node* givenNode);
        Node* findSucc(Node* givenNode);
        void destructorHelper(Node* victim);
        Node* copyHelper(const Node* copyNode) const;
    public:
        BSTree();
        ~BSTree();
        BSTree(const BSTree& cpy);
        BSTree& operator=(const BSTree& cpy);
        void insert(const string &newString);
        void remove(const string &key);
        bool search(const string &key) const;
        string largest() const;
        string smallest() const;
        int height(const string &word) const;
        int height(Node* currNode) const;
        void preOrder(Node* currNode) const;
        void preOrder() const;
        void postOrder(Node* currNode) const;
        void postOrder() const;
        void inOrder(Node* currNode) const;
        void inOrder() const;
};

#endif