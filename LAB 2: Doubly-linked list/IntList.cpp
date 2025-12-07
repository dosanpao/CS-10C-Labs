#include "IntList.h"
#include <iostream>

using namespace std;

IntList::IntList() {
    dummyHead = new IntNode(0);
    dummyTail = new IntNode(0);

    // Head and tail point to each other
    dummyHead->next = dummyTail;
    dummyHead->prev = nullptr;

    dummyTail->next = nullptr;
    dummyTail->prev = dummyHead;
}
IntList::~IntList() {
    IntNode* curr = dummyHead->next;
    while (curr != dummyTail) {
        IntNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    delete dummyHead;
    delete dummyTail;
}

IntList::IntList(const IntList& cpy) : IntList() {
    IntNode* curr = cpy.dummyHead->next;
    while (curr != cpy.dummyTail) {
        push_back(curr->data);
        curr = curr->next;
    }
}
IntList& IntList::operator=(const IntList& cpy) {
    if (this != &cpy) { // Checking if it is deleting itself
        IntNode* curr = dummyHead->next;
        while (curr != dummyTail) { // Deleting list
            IntNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        dummyHead->next = dummyTail;
        dummyTail->prev = dummyHead;

        curr = cpy.dummyHead->next;
        while (curr != cpy.dummyTail) { // Copying
            push_back(curr->data);
            curr = curr->next;
        }
    }
    return *this;
}


void IntList::push_front(int value) {
    IntNode* newNode = new IntNode(value);
    newNode->next = dummyHead->next;
    dummyHead->next->prev = newNode;
    dummyHead->next = newNode;
    newNode->prev = dummyHead;
}

void IntList::pop_front() {
    if (!empty()) {    
        IntNode* victim = dummyHead->next;
        dummyHead->next = dummyHead->next->next;
        dummyHead->next->prev = dummyHead;
        delete victim;
    }
}
void IntList::push_back(int value) {
    IntNode* newNode = new IntNode(value);
    newNode->prev = dummyTail->prev;
    dummyTail->prev->next = newNode;
    dummyTail->prev = newNode;
    newNode->next = dummyTail;
}
void IntList::pop_back() {
    if (!empty()) {
        IntNode* victim = dummyTail->prev;
        dummyTail->prev = dummyTail->prev->prev;
        dummyTail->prev->next = dummyTail;
        delete victim;
    } 
}
bool IntList::empty() const {
    if (dummyHead->next == dummyTail) {
        return true;
    }
    return false;
}
ostream& operator<<(ostream &out, const IntList& rhs) {
    IntNode* curr = rhs.dummyHead->next; // Start from head
    while (curr != rhs.dummyTail) {
        out << curr->data;
        curr = curr->next;
        if (curr != rhs.dummyTail) {
            out << ' ';
        }
    }
    return out;
}
void IntList::printReverse() const {
    IntNode* curr = dummyTail->prev; // Start from tail
    while (curr != dummyHead) {
        cout << curr->data;
        curr = curr->prev;
        if (curr != dummyHead) {
            cout << ' ';
        }
    }
}