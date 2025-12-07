#include "AVLTree.h"
#include <iostream>

AVLTree::~AVLTree() {
    delete root;
    root = nullptr;
}

AVLTree::AVLTree(const AVLTree& cpy) { 
    root = copyHelper(cpy.root);
}

AVLTree& AVLTree::operator=(const AVLTree& cpy) {
    if (this != &cpy) { // Execute if it is not trying to delete itself
        delete this;
        root = copyHelper(cpy.root);
    }
    return *this;
}

Node* AVLTree::copyHelper(Node* copyNode) const { // Recursive function to help copy constructor
    if (copyNode == nullptr) {
        return nullptr;
    }
    Node* newNode = new Node(copyNode->data);  
    newNode->left = copyHelper(copyNode);
    newNode->right = copyHelper(copyNode);
    
    return newNode;
}

void AVLTree::insert(const string& newString) { // Inserts into the BST and perform rotations if necessary
    Node* newNode = new Node(newString);

    if (root == nullptr) { // Inserting into an empty tree
        root = newNode;
        return;
    }

    Node* curr = root;
    while (curr != nullptr) {
        if (newString == curr->data) { // if the string is already in the tree
            curr->count++;
            delete newNode;
            newNode = nullptr;
            return;
        }
        if (newString < curr->data) {
            if (curr->left == nullptr) {
                curr->left = newNode;
                newNode->parent = curr;
                curr = nullptr; // exits while loop
            }
            else {
                curr = curr->left; // keep searching for insert spot
            }
        }
        else {
            if (curr->right == nullptr) {
                curr->right = newNode;
                newNode->parent = curr;
                curr = nullptr; // exits while loop
            }
            else {
                curr = curr->right; // keep searching for insert spot
            }
        }
    }
    
    newNode = findUnbalancedNode(newNode);
    while (newNode != nullptr) {
        rotate(newNode);
        newNode = findUnbalancedNode(newNode);
    }
}

int AVLTree::balanceFactor(Node* curr) const { // Return balance factor of a given node
    int leftHeight = -1; // If curr is null
    if (curr->left != nullptr) {
        leftHeight = curr->left->height;
    }
    int rightHeight = -1; // If curr is null
    if (curr->right != nullptr) {
        rightHeight = curr->right->height;
    }
    return leftHeight - rightHeight;
}
void AVLTree::printBalanceFactors() {
    printBalanceFactors(root); // calls recursive helper function 
    cout << endl;
}

Node* AVLTree::findUnbalancedNode(Node* curr) { // find and return closest unbalanced node to inserted node
    Node* findNode = curr;
    while (findNode != nullptr) {
        updateHeight(findNode); // update height as it goes up the tree from given node
        if (abs(balanceFactor(findNode)) == 2) {
            return findNode;
        }
        findNode = findNode->parent; // iterate up the tree
    }
    return nullptr;
}

void AVLTree::rotate(Node* curr) { // passes in node that needs to be rotated; checks for other balance cases
    if (balanceFactor(curr) == 2) { // Case 1 & 2
        if (balanceFactor(curr->left) == -1) { 
            rotateLeft(curr->left);
        }
        curr = rotateRight(curr); // 2
    }
    else if (balanceFactor(curr) == -2) { // Case 3 & 4
        if (balanceFactor(curr->right) == 1) {
            rotateRight(curr->right); // 3 
        }
        curr = rotateLeft(curr); // 4
    }
}

Node* AVLTree::rotateLeft(Node* curr) { // rotate the subtree to the left at a given node; returns subroot
    Node* rightLeftChild = curr->right->left;

    if (curr->parent != nullptr) { // if the given node has a parent 
        if (curr->parent->left == curr) {
            setChild(curr->parent, "left", curr->right);
        }
        else if (curr->parent->right == curr) {
            setChild(curr->parent, "right", curr->right);
        }
    }
    else { // Node is root
        root = curr->right;
        root->parent = nullptr;
    }
    setChild(curr->right, "left", curr);
    setChild(curr, "right", rightLeftChild);

    return curr->parent;
}

Node* AVLTree::rotateRight(Node* curr) { // rotate the subtree to the right at a given node; returns subroot
    Node* leftRightChild = curr->left->right;
    if (curr->parent != nullptr) { // if the given node has a parent 
        if (curr->parent->left == curr) {
            setChild(curr->parent, "left", curr->left);
        }
        else if (curr->parent->right == curr) {
            setChild(curr->parent, "right", curr->left);
        }
    }
    else { // Node is root
        root = curr->left;
        root->parent = nullptr;
    }
    setChild(curr->left, "right", curr);
    setChild(curr, "left", leftRightChild);

    return curr->parent;
}

void AVLTree::printBalanceFactors(Node* curr) { // Prints out the balance factor in order
    if (curr == nullptr) { // empty tree
        return;
    }
    printBalanceFactors(curr->left); 
    cout << curr->data << '(' << balanceFactor(curr) << "), ";
    printBalanceFactors(curr->right);
}

void AVLTree::updateHeight(Node* curr) { // updates the height of a given node
    // setting left and right height
    int leftHeight = -1;
    if (curr->left != nullptr) { 
        leftHeight = curr->left->height;
    }
    int rightHeight = -1;
    if (curr->right != nullptr) {
        rightHeight = curr->right->height;
    }
    curr->height = max(leftHeight, rightHeight) + 1; 
}
void AVLTree::setChild(Node* parent, string whichChild, Node* child) { // sets a given child to a given parent node
    if (whichChild != "left" && whichChild != "right") {
        return;
    }
    if (whichChild == "left") {
        parent->left = child;
    }
    else {
        parent->right = child;
    }
    if (child != nullptr) {
        child->parent = parent;
    }
    updateHeight(parent);
}
