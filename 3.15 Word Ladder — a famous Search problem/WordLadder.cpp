#include "WordLadder.h"

using namespace std;

#include <algorithm>
#include <stdexcept>

WordLadder::WordLadder(const string &filename) {
    ifstream dictionaryFS(filename);
    
    if (!dictionaryFS.is_open()) {
        throw runtime_error("Failed to open dictionary file");
    }
    
    string word;

    while (dictionaryFS >> word) { // Initializing dictionary
        if (word.size() != 5) {
            throw invalid_argument("A word did not have 5 characters");
        }
        dict.push_back(word);
    }
    
    dictionaryFS.close();
    
    if (dictionaryFS.is_open()) { 
        throw runtime_error("Dictionary File did not close correctly");
    }
}

void WordLadder::outputStack(stack<string> &currStack, ofstream &outFS) const { // output helper function
    vector<string> outputVec;
    while (!currStack.empty()) { // Reversing currStack
        outputVec.push_back(currStack.top());
        currStack.pop();
    }
    for (int i = outputVec.size() - 1; i >= 0; i--) { 
        outFS << outputVec[i] << ' ';
    }
    outFS << endl;
}

bool WordLadder::isOneLetterOff(const string &currWord, const string &word) const {  // Checking if currWord is one letter off from word
    int diffCount = 0;

    for (unsigned int i = 0; i < word.size(); ++i) { 
        if (currWord[i] != word[i]) { 
            if (++diffCount > 1) {
                return false;
            }
        }
    }
    return diffCount == 1;
}

void WordLadder::outputLadder(const string &start, const string &end, const string &outputFile) {
    ofstream outFS(outputFile);
    if (!outFS.is_open()) {
        throw runtime_error("Output file failed to open correctly");
    }
    
    // Checking if start and end are in dictionary
    bool startExists = find(dict.begin(), dict.end(), start) != dict.end();
    bool endExists = find(dict.begin(), dict.end(), end) != dict.end();

    if (!startExists || !endExists) {
        throw invalid_argument("Starting or ending word does not exist in the list");
    }

    stack<string> initialStack;
    queue<stack<string>> myQueue;
    initialStack.push(start);
    myQueue.push(initialStack);
    
    while (!myQueue.empty()) {   // Iterates until Word Ladder is found, or there is no word ladder
        stack<string> currStack = myQueue.front();
        myQueue.pop();
        string currWord = currStack.top();

        if (currWord == end) { // Ladder is made
            outputStack(currStack, outFS);
            return;
        }

        for (auto it = dict.begin(); it != dict.end();) { // Finding next word in dictionary
            const string &word = *it;

            if (isOneLetterOff(currWord, word)) {
                stack<string> newStack = currStack; // Pushing a new stack onto the queue
                newStack.push(word);
                myQueue.push(newStack);
                it = dict.erase(it); // Erase and it++
            }
            else {
                it++;
            }   
        }
    }
    
    outFS << "No Word Ladder Found." << endl;
}