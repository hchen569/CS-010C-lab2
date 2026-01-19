#include <iostream>
#include "Playlist.h"

void PlaylistNode::SetNext(PlaylistNode* nextSong) {
    this->nextNode = nextSong;
    return;
}
void PlaylistNode::InsertAfter(PlaylistNode* newSong) {
    newSong->SetNext(this->nextNode);
    this->nextNode = newSong;
    return;
}
Playlist::Playlist(){
    head = nullptr;
    tail = nullptr;
    namePlaylist = "none";
}
Playlist::Playlist(string name) {
    head = nullptr;
    tail = nullptr;
    namePlaylist = name;
}
Playlist::~Playlist() {
    PlaylistNode* current = head;
    while (current != nullptr) {
        PlaylistNode* next = current->GetNext();
        delete current;
        current = next;
    }
}
void Playlist::PrintMenu(){
    cout << namePlaylist << " PLAYLIST MENU\n"
    << "a- Add song\n"
    << "d- Remove song\n"
    << "c- Change position of song\n"
    << "s- Output songs by specific artist\n"
    << "t- Output total time of playlist (in seconds)\n"
    << "o- Output full playlist\n"
    << "q- Quit\n"
    << "Choose an option: ";
}
void Playlist::add(string uniqueID, string songName, string artistName, int songLength) {
    PlaylistNode* newSong = new PlaylistNode(uniqueID, songName, artistName, songLength, nullptr);
    // if playlist is empty
    if (head == nullptr) {
        head = newSong;
        tail = newSong;
    } else {
        tail->SetNext(newSong);
        tail = tail->GetNext();
    }
}
void Playlist::remove(string uniqueID){
    if (head == nullptr) {
        return;
    }
    PlaylistNode* current = head;
    PlaylistNode* prev = nullptr;
    while (current != nullptr) {
        if (current->GetID() == uniqueID) {
            if (prev == nullptr) {
                head = current->GetNext();
                if (head == nullptr) {
                    tail = nullptr;
                }
            } else {
                prev->SetNext(current->GetNext());
                if (current == tail) {
                    tail = prev;
                }
            }
            cout << "\"" << current->GetSongName() << "\" removed" << endl;
            delete current;
            return;
        }
        prev = current;
        current = current->GetNext();
    }
}

void Playlist::OutputFullPlaylist() {
    if (head == nullptr) {
        cout << "Playlist is empty" << endl;
        return;
    } else {
        cout << namePlaylist << " - OUTPUT FULL PLAYLIST" << endl;
        PlaylistNode* current = head;
        int pos = 1;
        while (current != nullptr) {
            cout << pos << "." << endl;
            current->PrintPlaylistNode();
            cout << endl;
            current = current->GetNext();
            pos++;
        }
    }
}

PlaylistNode::PlaylistNode() {
    uniqueID = "none";
    songName = "none";
    artistName = "none";
    songLength = 0;
    nextNode = nullptr;
}
PlaylistNode::PlaylistNode(string id, string song, string artist, int length, PlaylistNode* next) {
    uniqueID = id;
    songName = song;
    artistName = artist;
    songLength = length;
    nextNode = next;
}

string PlaylistNode::GetID() {
    return uniqueID;
}
int PlaylistNode::GetSongLength() {
    return songLength;
}
PlaylistNode* PlaylistNode::GetNext() {
    return nextNode;
}
string PlaylistNode::GetArtistName() {
    return artistName;
}
string PlaylistNode::GetSongName() {
    return songName;
}
void PlaylistNode::PrintPlaylistNode() {
    cout << "Unique ID: " << uniqueID << "\n"
    << "Song Name: " << songName << "\n"
    << "Artist Name: " << artistName << "\n"
    << "Song Length (in seconds): " << songLength << "\n\n";
}
void Playlist::ChangePosition(int oldPos, int newPos) {
    if (head == nullptr || oldPos == newPos) {
        return;
    }
    PlaylistNode* current = head;
    PlaylistNode* prev = nullptr;
    int currentPos = 1;
    while (current != nullptr && currentPos < oldPos) {
        prev = current;
        current = current->GetNext();
        currentPos++;
    }
    if (current == nullptr) {
        return;
    }
    if (prev == nullptr) {
        head = current->GetNext();
    } else {
        prev->SetNext(current->GetNext());
    }
    if (current == tail) {
        tail = prev;
    }
    PlaylistNode* target = head;
    PlaylistNode* targetPrev = nullptr;
    currentPos = 1;
    while (target != nullptr && currentPos < newPos) {
        targetPrev = target;
        target = target->GetNext();
        currentPos++;
    }
    if (targetPrev == nullptr) {
        current->SetNext(head);
        head = current;
    } else {
        current->SetNext(targetPrev->GetNext());
        targetPrev->SetNext(current);
    }
    if (current->GetNext() == nullptr) {
        tail = current;
    }
}
void Playlist::OutputSongsByArtist(string name) {
    if (head == nullptr) {
        cout << "Playlist is empty" << endl;
        return;
    } else {
        PlaylistNode* current = head;
        int pos = 1;
        while (current != nullptr) {
            if (current->GetArtistName() == name) {
                cout << pos << "." << endl;
                current->PrintPlaylistNode();
                cout << endl;
            }
            current = current->GetNext();
            pos++;
        }
    }
}
void Playlist::OutputTotalTime() {
    if (head == nullptr) {
        cout << "Total time: 0 seconds" << endl;
        return;
    }
    PlaylistNode* current = head;
    int total_time = 0;
    while (current != nullptr) {
        total_time += current->GetSongLength();
        current = current->GetNext();
    }
    cout << "Total time: " << total_time << " seconds" << endl;
}
