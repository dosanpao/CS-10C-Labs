#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <iostream>
using namespace std;

class PlaylistNode {
    public:
        PlaylistNode(string uniqueID = "none", string songName = "none", string artistName = "none", int songLength = 0);
        void InsertAfter(PlaylistNode* currNode);
        void SetNext(PlaylistNode* currNode);
        string GetID() const;
        string GetSongName() const;
        string GetArtistName() const;
        int GetSongLength() const;
        PlaylistNode* GetNext() const;
        void PrintPlaylistNode() const;

        ~PlaylistNode();
        PlaylistNode(PlaylistNode& cpy);
        PlaylistNode operator=(PlaylistNode& cpy);

    private:
        string uniqueID;
        string songName;
        string artistName;
        int songLength;
        PlaylistNode* nextNodePtr;
};

#endif