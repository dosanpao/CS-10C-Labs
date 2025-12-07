#include <string>

using namespace std;

class Node {
    public:
        Node(string str = "", int count = 1) : left(nullptr), right(nullptr), str(str), count(count) {};
        ~Node();
        Node(const Node &cpy);
        Node& operator=(const Node& cpy);
        string getString() const { return str; }
        void setString(const string& newString) { str = newString; }
        Node* getLeft() const { return left; }
        Node* getRight() const { return right; }
        void setLeft(Node* newNode) { left = newNode; }
        void setRight(Node* newNode) { right = newNode; }
        void increaseCount() { count++; }
        void decreaseCount() { count--; }
        int getCount() const { return count; }
        void setCount(int newCount) { count = newCount; }
    private:
        Node* left;
        Node* right;
        string str;
        int count;  
};