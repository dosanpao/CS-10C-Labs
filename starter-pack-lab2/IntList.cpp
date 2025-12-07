#include "IntList.h"

#include <iostream>
#include <exception>

using namespace std;

#define STRINGIZE(x) #x
#define STR(x) STRINGIZE(x)
#define HERE ("Broken at\n" __FILE__ ":" STR(__LINE__) ": broken")

#include <iostream>
ostream & operator<<(ostream &out, const IntList &rhs) {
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

IntList::~IntList() {

}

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

