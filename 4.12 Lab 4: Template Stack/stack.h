#pragma once
#include <stdexcept>
#include <string>

using namespace std;

using std::out_of_range;
using std::runtime_error;
using std::underflow_error;

template<typename T> // We can use any type
class stack {
    public:
        stack() { 
            size = 0;
        }
        void push(const T& val) { // adds val to stack
            if (size == MAX_SIZE) {
                throw out_of_range("Called push on full stack.");
            }
            else {
                data[size] = val;
                size++;
            }
        }
        void pop() { // pops one item from stack
            if (empty()) {
                throw out_of_range("Called pop on empty stack.");
            }
            else {
                size--;
            }   
        }
        void pop_two() { // pops top two items in stack
            if (empty() || size == 1) {
                throw out_of_range("Called pop_two on a stack of size " + to_string(size) + ".");
            }
            else {
                size -= 2;
            }
        }
        T& top() {
            if (empty()) {
                throw underflow_error("Called top on empty stack.");
            }
            else {
                return data[size - 1];
            }
        }
        const T& top() const { // returns top card
            if (empty()) {
                throw underflow_error("Called top on empty stack.");
            }
            else {
                return data[size - 1];
            }
        }       
        bool empty() const { // checks if stack is empty
            return size == 0;
        }
    private:
        static const int MAX_SIZE = 20;
        T data[MAX_SIZE];
        int size;
};

