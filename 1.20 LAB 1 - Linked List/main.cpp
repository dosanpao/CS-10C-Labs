#include "Playlist.h"
#include <string>
#include <iostream>

using namespace std;

void PrintMenu(const string& playlistTitle) {
    cout << playlistTitle << " PLAYLIST MENU" << endl;
    cout << "a - Add song" << endl;
    cout << "d - Remove song" << endl;
    cout << "c - Change position of song" << endl;
    cout << "s - Output songs by specific artist" << endl;
    cout << "t - Output total time of playlist (in seconds)" << endl;
    cout << "o - Output full playlist" << endl;
    cout << "q - Quit" << endl << endl;
    cout << "Choose an option:" << endl;
}


int main() {
    PlaylistNode* head = nullptr;
    PlaylistNode* tail = nullptr;
    string uniqueID, songName, artistName;
    int songLength;
    PlaylistNode* currNode = nullptr;

    string playlistTitle;

    cout << "Enter playlist's title:" << endl << endl;
    getline(cin, playlistTitle);
    
    char option; 

    do {
        PrintMenu(playlistTitle);
        cin >> option;
        if (option == 'a') {
            cout << "ADD SONG" << endl;
            cout << "Enter song's unique ID:";
            cin.ignore();
            getline(cin, uniqueID);
            cout << endl << "Enter song's name:";
            getline(cin, songName);
            cout << endl << "Enter artist's name:";
            getline(cin, artistName);
            cout << endl << "Enter song's length (in seconds):";
            cin >> songLength;
            cout << endl << endl;

            PlaylistNode* newNode = new PlaylistNode(uniqueID, songName, artistName, songLength);
            
            if (tail == nullptr) { // Checking if list is empty
                head = newNode;
                tail = newNode;
            }
            else {
                tail->InsertAfter(newNode);
                tail = newNode;
            }
        }
        else if (option == 'd') {
            cout << "REMOVE SONG" << endl;
            cout << "Enter song's unique ID:" << endl;
            cin >> uniqueID;

            currNode = head;
            if (currNode == nullptr) { // If list is empty, nothing deleted
            }
            else if (currNode->GetID() == uniqueID) { // Checking if head is the unique ID
                cout << '\"' << head->GetSongName() << '\"' << " removed." << endl << endl;
                PlaylistNode* victim = head;
                head = head->GetNext();
                if (victim == tail) {
                    tail = nullptr;
                }
                delete victim;
                victim = nullptr;
            }
            else {
                while (currNode != nullptr) {
                    if (currNode->GetNext()->GetID() == uniqueID) {
                        cout << '\"' << currNode->GetNext()->GetSongName() << '\"' << " removed." << endl << endl;
                        PlaylistNode* victim = currNode->GetNext();
                        currNode->SetNext(currNode->GetNext()->GetNext());
                        delete victim;
                        victim = nullptr;
                        break;
                    }
                }
            }
        }
        else if (option == 'c') {
            int songPosition, newPosition;

            cout << "CHANGE POSITION OF SONG" << endl;
            cout << "Enter song's current position:" << endl;
            cin >> songPosition;

            cout << "Enter new position for song:" << endl;
            cin >> newPosition;


            PlaylistNode* changeNode = head;
            PlaylistNode* prevNode = new PlaylistNode();
            prevNode->SetNext(changeNode);

            if (newPosition < 1) {
                newPosition = 1;
            }

            for (int i = 1; i < songPosition; i++) { // Finding the Node to be changed

                changeNode = changeNode->GetNext();
                prevNode = prevNode->GetNext();
                if (changeNode == tail) {
                    break;
                }
            }

            cout << '\"' << changeNode->GetSongName() << "\" moved to position " << newPosition << endl << endl;
            
            currNode = head;


            if (newPosition == 1) { // Checking if we are moving to the head
                prevNode->SetNext(changeNode->GetNext());
                changeNode->SetNext(currNode);
                head = changeNode; 
            }
            else {
                for (int i = 1; i < newPosition; i++) { // Finding Node before postion to insert after
                    if (newPosition < songPosition && i == newPosition - 1) {
                        break;
                    }
                    if (currNode == tail) {
                        break;
                    }
                    currNode = currNode->GetNext();
                }
                 prevNode->SetNext(changeNode->GetNext());
                if (songPosition == 1) { // Checking if we are moving the head
                    head = changeNode->GetNext();
                }
                if (changeNode == tail) {
                    prevNode = tail;
                }
            
                changeNode->SetNext(currNode->GetNext()); 
                currNode->SetNext(changeNode);
            }
        }
        else if (option == 's') {
            int i = 1;
            currNode = head;

            cout << "OUTPUT SONGS BY SPECIFIC ARTIST" << endl;
            cout << "Enter artist's name:" << endl;
            cin.ignore();
            getline(cin, artistName);
            cout << endl;

            while (currNode != nullptr) {
                if (currNode->GetArtistName() == artistName) {
                    cout << i << '.' << endl;
                    currNode->PrintPlaylistNode();
                    cout << endl;
                }
                currNode = currNode->GetNext();
                i++;
            }
        }
        else if (option == 't') {
            int sum = 0;
            currNode = head;

            while (currNode != nullptr) {
                sum += currNode->GetSongLength();
                currNode = currNode->GetNext();
            }

            cout << "OUTPUT TOTAL TIME OF PLAYLIST (IN SECONDS)" << endl;
            cout << "Total time: " << sum << " seconds" << endl << endl;
        }

        else if (option == 'o') {
            cout << playlistTitle << " - OUTPUT FULL PLAYLIST" << endl;
            if (tail == nullptr) {
                cout << "Playlist is empty" << endl << endl;
            }
            else {
                
                int i = 1;
                currNode = head;

                while (currNode != nullptr) {
                    cout << i << '.' << endl;
                    currNode->PrintPlaylistNode();
                    cout << endl;
                    currNode = currNode->GetNext();
                    i++;
                }
            }
        }
    } while (option != 'q');

    return 0;
}