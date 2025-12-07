#include "IntList.h"
#include <iostream>

using namespace std;

int main() {
    IntList testingList;
    
    //Testing an empty list
    cout << "Testing empty() function:" << endl;
    if (testingList.empty() != true) {
        cout << "Error with .empty()" << endl << endl;
    }
    testingList.pop_front();
    testingList.pop_back();

    // Function tests
    cout << "Testing push_front:" << endl;
    testingList.push_front(1);
    testingList.push_front(2);
    testingList.push_front(3);
    cout << "Expected: 3 2 1" << endl;
    cout << "Test List: " << testingList << endl;
    cout << "Reverse: ";
    testingList.printReverse();
    cout << endl << endl;

    cout << "Testing pop_front():" << endl;
    testingList.pop_front();
    cout << "Expected: 2 1" << endl;
    cout << "Test List: " << testingList << endl;
    cout << "Reverse: ";
    testingList.printReverse();
    cout << endl << endl;

    cout << "Testing push_back():" << endl;
    testingList.push_back(4);
    testingList.push_back(5);
    testingList.push_back(6);
    cout << "Expected: 2 1 4 5 6" << endl;
    cout << "Test List: " << testingList << endl;
    cout << "Reverse: ";
    testingList.printReverse();
    cout << endl << endl;

    cout << "Testing pop_back():" << endl;
    testingList.pop_back();
    cout << "Expected: 2 1 4 5" << endl;
    cout << "Test List: " << testingList << endl; 
    cout << "Reverse: ";
    testingList.printReverse();
    cout << endl << endl;

    // Testing copy constructor
    IntList copyList(testingList);
    cout << "Copied List: " << copyList << endl;

    //Testing copy assignment operator
    copyList = testingList;
    cout << "Copied List: " << copyList << endl; 
    
    return 0;
}