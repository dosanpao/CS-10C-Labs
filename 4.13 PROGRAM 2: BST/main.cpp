#include <iostream>
#include <limits>
#include "BSTree.h"

using namespace std;

void printOrders(BSTree *tree) { // Prints out BST in all 3 Order types
  cout << "Preorder = ";
  tree->preOrder( );
  cout << endl << "Inorder = ";
  tree->inOrder( );
  cout << endl << "Postorder = " ;
  tree->postOrder( );
  cout << endl;
}

int menu() {
  int choice = 0;
  cout << endl << "Enter menu choice: ";
  cout << endl;
  cout 
    << "1. Insert" << endl
    << "2. Remove" << endl
    << "3. Print" << endl
    << "4. Search" << endl
    << "5. Smallest" << endl
    << "6. Largest" << endl
    << "7. Height" << endl
    << "8. Quit" << endl;
  cin >> choice;

  if (choice < 1 || choice > 8) { // If user doesn't input a valid choice, quit
    return 8;
  }

  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  return choice;
}

int main( ) {

    BSTree tree;

    int choice = menu();
    string entry;
  
    while (choice != 8) { // Ends if user inputs anything other than 1-7
      if (choice == 1) { // Inserts a string into the BST
        cout << "Enter string to insert: ";
        getline(cin, entry);
        cout << endl;
        tree.insert(entry);
      } 
      else if (choice == 2) { // Removes a string from BST
        cout << "Enter string to remove: ";
        getline(cin, entry);
        cout << endl;
        tree.remove(entry);
      } 
      else if (choice == 3) { // Print all orders of BST
        printOrders(&tree);
      } 
      else if (choice == 4) { // Search for a string in BST
        cout << "Enter string to search for: ";
        getline(cin, entry);
        cout << endl;
        if (tree.search(entry)) {
          cout << "Found" << endl;
        }
        else {
          cout << "Not Found" << endl;
        }
      } 
      else if (choice == 5) { // Prints smallest string in BST
        cout << "Smallest: ";
        cout << tree.smallest() << endl;
      } 
      else if (choice == 6) { // Prints largest string in BST
        cout << "Largest: ";
        cout << tree.largest() << endl;
      } 
      else if (choice == 7) { // Will find the height of a subtree rooted at a given string
        cout << "Enter string: ";
        getline(cin, entry);
        cout << endl;
        cout << "Height of subtree rooted at " << entry << ": " << tree.height(entry) << endl;
      }
      choice = menu();
    }
    return 0;
}

