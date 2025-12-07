#include "IntList.h"

#include <iostream>
#include <exception>

using namespace std;

#define STRINGIZE(x) #x
#define STR(x) STRINGIZE(x)
#define HERE ("Broken at\n" __FILE__ ":" STR(__LINE__) ": broken")

IntList::IntList() : dummyHead(-1), dummyTail(-1) {
    dummyHead.prev = nullptr;
    dummyHead.next = &dummyTail;

    dummyTail.prev = &dummyHead;
    dummyTail.next = nullptr;
  }

IntList::~IntList() {
    /*
    while (empty()) {
        pop_back();
    }
    */
}

/*
IntList::IntList(const IntList& cpy) {
    
    IntNode* curr = cpy.dummyHead.next;
    while (curr != &cpy.dummyTail) {
        push_back(curr->data);
        curr = curr->next;
    }
    
}


IntList& IntList::operator=(const IntList& cpy) {
    delete this;
    IntNode* curr = cpy.dummyHead.next;
    while (curr != &dummyTail) {
        push_front(curr->data);
    }
    return *this;
}
*/

void IntList::push_front(int value) {
    IntNode* newNode = new IntNode(value);
    newNode->next = dummyHead.next;
    dummyHead.next->prev = newNode;
    dummyHead.next = newNode;
    newNode->prev = &dummyHead;
}

void IntList::pop_front() {
    if (!empty()) {    
        IntNode* victim = dummyHead.next;
        dummyHead.next = dummyHead.next->next;
        dummyHead.next->prev = &dummyHead;
        delete victim;
    }
}
void IntList::push_back(int value) {
    IntNode* newNode = new IntNode(value);
    newNode->prev = dummyTail.prev;
    dummyTail.prev->next = newNode;
    dummyTail.prev = newNode;
    newNode->next = &dummyTail;
}
void IntList::pop_back() {
    if (!empty()) {
        IntNode* victim = dummyTail.prev;
        dummyTail.prev->prev->next = &dummyTail;
        dummyTail.prev = dummyTail.prev->prev;
        delete victim;
    } 
}
bool IntList::empty() const {
    if (dummyHead.next == &dummyTail) {
        return true;
    }
    return false;
}
ostream& operator<<(ostream &out, const IntList& rhs) {
    IntNode* curr = rhs.dummyHead.next;
    while (curr != &rhs.dummyTail) {
        out << curr->data;
        curr = curr->next;
        if (curr != &rhs.dummyTail) {
            out << ' ';
        }
    }
    return out;
}
void IntList::printReverse() const {
    IntNode* curr = dummyTail.prev;
    while (curr != &dummyHead) {
        cout << curr->data;
        curr = curr->prev;
        if (curr != &dummyHead) {
            cout << ' ';
        }
    }
}