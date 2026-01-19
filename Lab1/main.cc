#include <iostream>
#include "Playlist.h"
using std::cin;
using std::cout;
using std::endl;
using std::getline;
using std::string;
int main() {
    string playlistTitle;
    std::cout << "Enter playlist title: ";
    getline(std::cin, playlistTitle);
    cout << endl;

    Playlist playlist(playlistTitle);
    playlist.add("TS001", "Love Story", "Taylor Swift", 215);
    playlist.add("TS002", "Blank Space", "Taylor Swift", 231);
    playlist.add("TS003", "Shake It Off", "Taylor Swift", 219);
    playlist.add("TS004", "Bad Blood", "Taylor Swift", 211);
    playlist.add("TS005", "You Belong With Me", "Taylor Swift", 231);
    char choice;
    do {
        playlist.PrintMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 'a': {
                string id, song, artist;
                int length;
                cout << "ADD SONG" << endl;
                cout << "Enter song's unique ID: " << endl;
                getline(cin, id);
                cout << "Enter song's name: ";
                getline(cin, song);
                cout << "Enter artist's name: ";
                getline(cin, artist);
                cout << "Enter song's length (in seconds): ";
                cin >> length;
                cin.ignore();
                playlist.add(id, song, artist, length);
                break;
            }
            case 'd': {
                string id;
                cout << "REMOVE SONG" << endl;
                cout << "Enter song's unique ID: " << endl;
                getline(cin, id);
                playlist.remove(id);
                break;
            }
            case 'c': {
                int oldPos, newPos;
                cout << "CHANGE POSITION OF SONG" << endl;
                cout << "Enter song's current position: ";
                cin >> oldPos;
                cout << "Enter new position for song: ";
                cin >> newPos;
                cin.ignore();
                playlist.ChangePosition(oldPos, newPos);
                break;
            }
            case 's': {
                string artist;
                cout << "OUTPUT SONGS BY SPECIFIC ARTIST" << endl;
                cout << "Enter artist's name: ";
                getline(cin, artist);
                playlist.OutputSongsByArtist(artist);
                break;
            }
            case 't': {
                cout << "OUTPUT TOTAL TIME OF PLAYLIST (IN SECONDS)" << endl;
                playlist.OutputTotalTime();
                break;
            }
            case 'o': {
                cout << playlistTitle << " - OUTPUT FULL PLAYLIST" << endl;
                playlist.OutputFullPlaylist();
                break;
            }
            case 'q':
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid option. Please try again." << endl;
        }
    } while (choice != 'q');
    return 0;
}