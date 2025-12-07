#pragma once
#include <string>

using namespace std;

class Node {
    friend class AVLTree;
private:
    Node* left;
    Node* right;
    Node* parent;
    string data;
    int count;
    int height;
public:
    Node();
    Node(const string& data);
    ~Node();
    Node(const Node &cpy);
    Node& operator=(const Node& cpy);
};