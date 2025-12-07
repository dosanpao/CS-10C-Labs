#include "Playlist.h"
#include <string>
#include <iostream>

using namespace std;

PlaylistNode::PlaylistNode(string uniqueID, string songName, string artistName, int songLength) : uniqueID(uniqueID), songName(songName), artistName(artistName), songLength(songLength), nextNodePtr(0) {
}

void PlaylistNode::InsertAfter(PlaylistNode* currNode) {
    currNode->nextNodePtr = nextNodePtr;
    nextNodePtr = currNode;
}

void PlaylistNode::SetNext(PlaylistNode* currNode) {
    nextNodePtr = currNode;
}

string PlaylistNode::GetID() const {
    return uniqueID;
}

string PlaylistNode::GetSongName() const {
    return songName;
}

string PlaylistNode::GetArtistName() const {
    return artistName;
}

int PlaylistNode::GetSongLength() const {
    return songLength;
}

PlaylistNode* PlaylistNode::GetNext() const {
    return nextNodePtr;
}

void PlaylistNode::PrintPlaylistNode() const {
    cout << "Unique ID: " << uniqueID << endl;
    cout << "Song Name: " << songName << endl;
    cout << "Artist Name: " << artistName << endl; 
    cout << "Song Length (in seconds): " << songLength << endl;
}

PlaylistNode::~PlaylistNode() {
    delete nextNodePtr;
}

PlaylistNode::PlaylistNode(PlaylistNode& cpy) {
    uniqueID = cpy.GetID();
    songName = cpy.GetSongName();
    artistName = cpy.GetArtistName();
    songLength = cpy.GetSongLength();
    nextNodePtr = cpy.GetNext();
}

PlaylistNode PlaylistNode::operator=(PlaylistNode& cpy) {
    delete this;
    
    uniqueID = cpy.GetID();
    songName = cpy.GetSongName();
    artistName = cpy.GetArtistName();
    songLength = cpy.GetSongLength();
    nextNodePtr = cpy.GetNext();

    return *this;
}