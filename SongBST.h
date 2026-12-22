#ifndef SONGBST_H_INCLUDED
#define SONGBST_H_INCLUDED
#include "Song.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

template<class T>
struct BSTNode {
T* song;
BSTNode<T>* left;
BSTNode<T>* right;
BSTNode(T* s);
};

// Two Binary Search Trees (by title and by artist) for fast song lookup
template<class T>
class SongBST {
private:
BSTNode<T>* TitleRoot;
BSTNode<T>* ArtistRoot;
void destroyTree(BSTNode<T>* p);

public:
SongBST();

void insertTitle(BSTNode<T>*& p, T* song);
void insertTitle(T* song);

void insertArtist(BSTNode<T>*& p, T* song);
void insertArtist(T* song);

void inorderTitle(BSTNode<T>* p);
void inorderTitle();

void inorderArtist(BSTNode<T>* p);
void inorderArtist();

T* findTitle(BSTNode<T>* p, string t);
T* findTitle(string t);

void searchArtist(BSTNode<T>* p, string a, vector<T*>& songs);
vector<T*> searchArtist(string a);

vector<T*> findMatches(string query, bool byArtist);

~SongBST();
};

#endif
