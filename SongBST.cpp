
#include "SongBST.h"
#include <algorithm>
#include <cctype>

template<class T>
BSTNode<T>::BSTNode(T* s) {
song = s;
left = nullptr;
right = nullptr;
}

template<class T>
SongBST<T>::SongBST() {
TitleRoot = nullptr;
ArtistRoot = nullptr;
}

template<class T>
void SongBST<T>::insertTitle(BSTNode<T>*& p, T* song) {

if (p == nullptr) {
    p = new BSTNode<T>(song);
    return;
}

if (song->title < p->song->title) {
    insertTitle(p->left, song);
}
else {
    insertTitle(p->right, song);
}
}

template<class T>
void SongBST<T>::insertTitle(T* song) {
    insertTitle(TitleRoot, song);
}

template<class T>
void SongBST<T>::insertArtist(BSTNode<T>*& p, T* song) {

if (p == nullptr) {
    p = new BSTNode<T>(song);
    return;
}

if (song->artist < p->song->artist) {
    insertArtist(p->left, song);
}
else {
    insertArtist(p->right, song);
}
}

template<class T>
void SongBST<T>::insertArtist(T* song) {
    insertArtist(ArtistRoot, song);
}

template<class T>
void SongBST<T>::inorderTitle(BSTNode<T>* p) {

if (p == nullptr) {
    return;
}

inorderTitle(p->left);

cout << p->song->title << " - "<< p->song->artist << endl;
inorderTitle(p->right);
}

template<class T>
void SongBST<T>::inorderTitle() {
    inorderTitle(TitleRoot);
}


template<class T>
void SongBST<T>::inorderArtist(BSTNode<T>* p) {

if (p == nullptr) {
    return;
}

inorderArtist(p->left);

cout << p->song->artist << " - "<< p->song->title << endl;

inorderArtist(p->right);
}

template<class T>
void SongBST<T>::inorderArtist() {
    inorderArtist(ArtistRoot);
}

// Standard BST search by exact song title
template<class T>
T* SongBST<T>::findTitle(BSTNode<T>* p, string t) {

if (p == nullptr) {
    return nullptr;
}

if (p->song->title == t) {
    return p->song;
}

if (t < p->song->title) {
    return findTitle(p->left, t);
}
else {
return findTitle(p->right, t);
}
}

template<class T>
T* SongBST<T>::findTitle(string t) {
    return findTitle(TitleRoot, t);
}

// Traverse the artist BST in-order to collect all songs matching the artist
template<class T>
void SongBST<T>::searchArtist(BSTNode<T>* p,string a,vector<T*>& songs) {

if (p == nullptr) {
    return;
}

searchArtist(p->left, a, songs);

if (p->song->artist == a) {
    songs.push_back(p->song);
}

searchArtist(p->right, a, songs);
}

template<class T>
vector<T*> SongBST<T>::searchArtist(string a) {

vector<T*> songs;

searchArtist(ArtistRoot, a, songs);

return songs;
}

// Case-insensitive partial search across the title or artist BST (used by GUI)
template<class T>
vector<T*> SongBST<T>::findMatches(string query, bool byArtist) {
    auto toLower = [](string s) {
        transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
        return s;
    };
    string needle = toLower(query);
    vector<T*> matches;
    auto collect = [&](auto& self, BSTNode<T>* p) -> void {
        if (p == nullptr) return;
        self(self, p->left);
        string hay = toLower(byArtist ? p->song->artist : p->song->title);
        if (needle.empty() || hay.find(needle) != string::npos) {
            matches.push_back(p->song);
        }
        self(self, p->right);
    };
    collect(collect, byArtist ? ArtistRoot : TitleRoot);
    return matches;
}

template<class T>
void SongBST<T>::destroyTree(BSTNode<T>* p) {

if (p == nullptr) {
    return;
}

destroyTree(p->left);
destroyTree(p->right);

delete p;
}

template<class T>
SongBST<T>::~SongBST() {
    destroyTree(TitleRoot);
    destroyTree(ArtistRoot);
}

template class SongBST<Song>;
