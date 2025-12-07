#include "BSTree.h"

BSTree::BSTree() {
    root = nullptr;
}

BSTree::~BSTree() {
    destructorHelper(root);
}

BSTree::BSTree(const BSTree& cpy) { 
    root = copyHelper(cpy.root);
}

BSTree& BSTree::operator=(const BSTree& cpy) {
    if (this != &cpy) { // Execute if it is not trying to delete itself
        destructorHelper(root);
        root = copyHelper(cpy.root);
    }
    return *this;
}

void BSTree::destructorHelper(Node* victim) { // Recursive function to help destructor
    if (victim != nullptr) { 
        destructorHelper(victim->getLeft());
        destructorHelper(victim->getRight());
        remove(victim->getString()); // Deleting every leaf until root is deleted
    }
}

Node* BSTree::copyHelper(const Node* copyNode) const { // Recursive function to help copy constructor
    if (copyNode == nullptr) {
        return nullptr;
    }

    Node* newNode = new Node(copyNode->getString());  
    newNode->setLeft(copyHelper(copyNode->getLeft()));
    newNode->setRight(copyHelper(copyNode->getRight()));
    
    return newNode;
}

Node* BSTree::findPred(Node* givenNode) { // find predecesor to given Node
    Node* currNode = givenNode->getLeft();
    while (currNode->getRight() != nullptr) {
        currNode = currNode->getRight();
    }
    return currNode;
}

Node* BSTree::findSucc(Node* givenNode) { // find successor to given Node
    Node* currNode = nullptr;
    currNode = givenNode->getRight();
    while (currNode->getLeft() != nullptr) {
        currNode = currNode->getLeft();
    }
    return currNode;
}

void BSTree::insert(const string &newString) {
    Node* newNode = new Node(newString);
    if (root == nullptr)  { // Checking if we are going to insert into an empty tree
        root = newNode;
    }
    else {
        Node* currNode = root;
        while (currNode != nullptr) { 
            if (newString == currNode->getString()) { // If node is already in BSTree
                currNode->increaseCount();
                delete newNode;
                newNode = nullptr;
                return;
            }
            else if (newString < currNode->getString()) { // Checks to see if we need to move left or insert as a leaf
                if (currNode->getLeft() == nullptr) { 
                    currNode->setLeft(newNode);
                    return;
                }
                else {
                    currNode = currNode->getLeft();
                }
            }
            else {
                if (currNode->getRight() == nullptr) {// Checks to see if we need to move right or insert as a lead
                    currNode->setRight(newNode);
                    return;
                }
                else {
                    currNode = currNode->getRight();
                }
            }
        }
    }
}
void BSTree::remove(const string &key) {
    Node *parentNode = nullptr;
    Node *currNode = root;

    while (currNode != nullptr) {
        if (key == currNode->getString()) {
            if (currNode->getCount() > 1) { // If there was a duplicate
                currNode->decreaseCount();
                return;
            }
            if (currNode->getLeft() == nullptr && currNode->getRight() == nullptr) { // Removing leaf node
                if (parentNode == nullptr) { // If we are removing only node in tree
                    delete root;
                    root = nullptr;
                    return;
                }
                else if (parentNode->getLeft() == currNode) { 
                    parentNode->setLeft(nullptr);
                }
                else {
                    parentNode->setRight(nullptr);
                }
                delete currNode;
                currNode = nullptr;
                return;
            }
            else {
                if (currNode->getLeft() != nullptr) { // Removing a node with a left child
                    Node* replacement = findPred(currNode); // Finding predecessor
                
                    string replaceString = replacement->getString();
                    int replaceCount = replacement->getCount();
                    
                    replacement->setCount(1); // ensures remove will work if it has duplicates
                    
                    remove(replacement->getString());
                    currNode->setString(replaceString);
                    currNode->setCount(replaceCount);
                    return;
                }
                else { // Removing a node without a left child
                    Node* replacement = findSucc(currNode); // Finding successor
                    string replaceString = replacement->getString();
                    int replaceCount = replacement->getCount();
                    
                    replacement->setCount(1); // ensures remove will work if it has duplicates

                    remove(replacement->getString());
                    currNode->setString(replaceString);
                    currNode->setCount(replaceCount);
                    return;
                }
            }
        }
        else if (key < currNode->getString()) { // Go to left child
            parentNode = currNode;
            currNode = currNode->getLeft();
        }
        else { // Go to right child
            parentNode = currNode;
            currNode = currNode->getRight();
        }
    }
}

bool BSTree::search(const string &key) const { 
    Node* currNode = root;
    while (currNode != nullptr) {
        if (key == currNode->getString()) {
            return true;
        }
        else if (key < currNode->getString()) {
            currNode = currNode->getLeft();
        }
        else {
            currNode = currNode->getRight();
        }
    }
    return false;
}
string BSTree::largest() const { // Finds and returns largest string
    if (root == nullptr) {
        return "";
    }
    Node* currNode = root;
    while (currNode->getRight() != nullptr) { // Goes to very right node
        currNode = currNode->getRight();
    }
    return currNode->getString();
}

string BSTree::smallest() const { // Finds and return large string
    if (root == nullptr) {
        return "";
    }
    Node* currNode = root;
    while (currNode->getLeft() != nullptr) { // Goes to very left node
        currNode = currNode->getLeft();
    }
    return currNode->getString();
}

int BSTree::height(const string &word) const { // Returns the height of subtree starting from a given string
    Node* currNode = root;

    while (currNode != nullptr) {
        if (word == currNode->getString()) {
            return height(currNode); // Use recursive helper function
        }
        else if (word < currNode->getString()) {
            currNode = currNode->getLeft();
        }
        else {
            currNode = currNode->getRight();
        }
    }
    return -1; // string doesn't exist
}

int BSTree::height(Node* currNode) const { // Computes the height of entire subtree given the starting node 
    if (currNode == nullptr) {
        return -1;
    }
    int leftHeight = height(currNode->getLeft());
    int rightHeight = height(currNode->getRight());
    return 1 + max(leftHeight, rightHeight);
}

void BSTree::preOrder(Node* currNode) const { // Prints preorder of tree given a Node recursively
    if (currNode == nullptr) {
        return;
    }
    else {
        cout << currNode->getString() << '(' << currNode->getCount() << ")" << ", ";
        preOrder(currNode->getLeft());
        preOrder(currNode->getRight());
    }
}

void BSTree::preOrder() const {
    preOrder(root);
}

void BSTree::postOrder(Node* currNode) const { // Prints postorder of tree given a Node recursively
    if (currNode == nullptr) {
        return;
    }
    else {
        postOrder(currNode->getLeft());
        postOrder(currNode->getRight());
        cout << currNode->getString() << '(' << currNode->getCount() << ")" << ", ";
    }
}

void BSTree::postOrder() const {
    postOrder(root);
}

void BSTree::inOrder(Node* currNode) const { // Prints inorder of tree given a Node recursively
    if (currNode == nullptr) {
        return;
    }
    else {
        inOrder(currNode->getLeft());
        cout << currNode->getString() << '(' << currNode->getCount() << ")" << ", ";
        inOrder(currNode->getRight());
    }
}

void BSTree::inOrder() const {
    inOrder(root);
}