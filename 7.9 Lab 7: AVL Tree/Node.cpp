#include "Node.h"

Node::Node() {
    left = nullptr;
    right = nullptr;
    parent = nullptr;
    count = 1;
    height = -1;
}

Node::Node(const string& str) {
    left = nullptr;
    right = nullptr;
    parent = nullptr;
    data = str;
    count = 1;
    height = -1;
}

Node::~Node() {
    delete left;
    delete right;
    left = nullptr;
    right = nullptr;
}

Node::Node(const Node &cpy) {
    if (cpy.left) {
        left = new Node(*cpy.left);
    }
    if (cpy.right) {
        right = new Node(*cpy.right);
    }
    data = cpy.data;
    count = cpy.count;
}

Node& Node::operator=(const Node& cpy) {
    if (this != &cpy) {
        delete left;
        delete right;
        left = nullptr;
        right = nullptr;
        data = cpy.data;
        count = cpy.count;
        if (cpy.left) {
            left = new Node(*cpy.left);
        }
        if (cpy.right) {
            right = new Node(*cpy.right);
        }
    }
    return *this;
}