#include "Node.h"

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
    str = cpy.str;
    count = cpy.count;
}

Node& Node::operator=(const Node& cpy) {
    if (this != &cpy) {
        delete left;
        delete right;
        left = nullptr;
        right = nullptr;
        str = cpy.str;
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