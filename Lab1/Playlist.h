#ifndef PLAYLIST_H
#define PLAYLIST_H
#include <string>
#include <iostream>
using std::cout;
using std::cin;
using std::endl;
using std::string;

class PlaylistNode {
    private:
        string uniqueID;
        string songName;
        string artistName;
        int songLength;
        PlaylistNode* nextNode;
    public:
        //member functions
        PlaylistNode();
        PlaylistNode(string, string, string, int, PlaylistNode* = nullptr);
        void InsertAfter(PlaylistNode*);
        void SetNext(PlaylistNode*);
        string GetID();
        int GetSongLength();
        PlaylistNode* GetNext();
        string GetArtistName();
        string GetSongName();
        void PrintPlaylistNode();
};
class Playlist {
    private:
        PlaylistNode* head = nullptr;
        PlaylistNode* tail = nullptr;
        string namePlaylist;
    public:
        //constructors
        Playlist();
        Playlist(string);
        ~Playlist();
        // member functions
        void PrintMenu();
        void add(string, string, string, int);
        void remove(string);
        void OutputFullPlaylist();
        void ChangePosition(int, int);
        void OutputSongsByArtist(string);
        void OutputTotalTime();

};
#endif