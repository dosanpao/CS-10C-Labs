#include "Heap.h"
#include <stdexcept>
#include <iostream>

  /*Initializes an empty heap.*/
Heap::Heap() {
  numItems = 0;
}
Heap::~Heap(){
  delete[] arr;
}

void Heap::trickleDown(int currIndex) { // Called by dequeue to help move the root down to the appropriete location 
  int childIndex = 2 * currIndex + 1;
  int currPriority = arr[currIndex]->getPriority();

  while (childIndex < numItems) { //Iterates until finished sorting array
    int maxPriority = currPriority;
    int maxIndex = -1; // Not set yet

    for (int i = 0; i < 2 && i + childIndex < numItems; i++) { // Finding index of max priority between the children
      if (arr[i + childIndex]->getPriority() > maxPriority) {
        maxPriority = arr[i + childIndex]->getPriority();
        maxIndex = i + childIndex;
      }
    }

    if (maxPriority == currPriority) {
      return;
    }
    // Swapping
    std::swap(arr[currIndex], arr[maxIndex]);
    currIndex = maxIndex;
    childIndex = 2 * currIndex + 1;
  }
}
// Helper function for enqueue
void Heap::trickleUp(int currIndex) {
    int parentIndex;

    while (currIndex > 0) { // Iterates until finished sorting array
        parentIndex = (currIndex - 1) / 2;
        if (arr[currIndex]->getPriority() <= arr[parentIndex]->getPriority()) {
            return;
        }
        // Swapping node at currIndex with parent node 
        std::swap(arr[currIndex], arr[parentIndex]);
        currIndex = parentIndex;
    }
}
  /*Inserts a PrintJob to the heap without
  violating max-heap properties.*/
void Heap::enqueue (PrintJob* queueJob) {
  if (numItems == MAX_HEAP_SIZE) {
      throw runtime_error("Tried to enqueue on full queue");
  }
  arr[numItems] = queueJob;
  trickleUp(numItems);
  numItems++;
}

  /*Removes the node with highest priority from the heap. 
  Follow the algorithm on priority-queue slides. */
void Heap::dequeue() {
  if (numItems == 0) {
    throw runtime_error("Tried to enqueue on an empty queue");
  }
  std::swap(arr[0], arr[numItems - 1]);
  delete arr[numItems - 1];
  numItems--;
  trickleDown(0);
}

  /*Returns the node with highest priority.*/
PrintJob* Heap::highest() const {
  if (numItems == 0) {
    return nullptr;
  } 
  return arr[0];
}

  /*Prints the PrintJob with highest priority in the following format:
  Priority: priority, Job Number: jobNum, Number of Pages: numPages
  (Add a new line at the end.)*/
void Heap::print() const {
  if (numItems == 0) {
    throw runtime_error("Tried to print job on an empty queue.");
  }
  cout << "Priority: " << arr[0]->getPriority() << ", Job Number: " << arr[0]->getJobNumber() << ", Number of Pages: " << arr[0]->getPages() << endl; 
}