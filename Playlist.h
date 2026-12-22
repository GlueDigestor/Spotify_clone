#ifndef PLAYLIST_H_INCLUDED
#define PLAYLIST_H_INCLUDED
#include <vector>
#include <iostream>
#include "Song.h"
#include "SongTree.h"

using namespace std;

template<class T>
struct Node {
    T* song;
    Node* next;
    Node* prev;

    Node(T* s) {
        song = s;
        next = nullptr;
        prev = nullptr;
    }
};

// Circular doubly linked list storing pointers to songs in a playlist
template<class T>
class Playlist {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;
    string name;
    Node<T>* current;

public:
Playlist();
void editPlaylistName(string n);
string getPlaylistName();
void addSongFront(T* song);
void addSongBack(T* song);
void addSongAt(T* song, int location);
void displayPlaylist();
int SongCount();
void deleteSong(int ID);
void buildTree(SongTree<T>& tree);
T* setCurrentSong(int ID);
T* nextSong();
T* previousSong();
int getFirstSongID();
void getSongIDs(vector<int>& IDs);
bool containsSong(int ID);
double getTotalDuration();
bool removeDuplicates();
vector<T*> getSongs();
void clear();
~Playlist();
};

#endif
