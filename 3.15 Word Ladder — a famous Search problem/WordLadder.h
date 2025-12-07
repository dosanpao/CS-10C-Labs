#include <iostream>
#include <string>
#include <list>
#include <stack>
#include <queue>
#include <fstream>

using namespace std;

class WordLadder {

  private:
    list<string> dict; 
    bool isOneLetterOff(const string &start, const string &word) const;
    void outputStack(stack<string> &currStack, ofstream &outFS) const;
    
  public:
    WordLadder(const string &filename);
    void outputLadder(const string &start, const string &end, const string &outputFile);
};