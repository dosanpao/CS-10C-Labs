#ifndef __HEAP_H
#define __HEAP_H

#include "PrintJob.h"

const int MAX_HEAP_SIZE = 10;

class Heap {
private:
  PrintJob* arr[MAX_HEAP_SIZE];     
  int numItems;
public:
  Heap();
  ~Heap();
  Heap(Heap& cpy) = delete;
  Heap& operator=(Heap& cpy) = delete;

  void enqueue(PrintJob* queueJob);
  void dequeue();
  PrintJob* highest () const;
  void print() const;

private:
  void trickleDown(int currIndex);
  void trickleUp(int currIndex);
};
#endif