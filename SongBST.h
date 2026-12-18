#ifndef SONGBST_H_INCLUDED
#define SONGBST_H_INCLUDED
#include "Song.h"
#include <vector>

template <class T>
struct BSTNode{
T* song;
BSTNode<T>* left;
BSTNode<T>* right;

BSTNode(T* s){
song = s;
left = nullptr;
right = nullptr;
}

};
template <class T>
class SongBST{
private:
  BSTNode<T>* TitleRoot;
  BSTNode<T>* ArtistRoot;
public:
SongBST(){
    TitleRoot = nullptr;
    ArtistRoot = nullptr;
}

void insertTitle(BSTNode<T>*& p , T* song){

if(p==nullptr){
    p= new BSTNode<T>(song);
    return;
}
if(song->title < p->song->title){
    insertTitle(p->left , song);
}
else if(song->title >= p->song->title){
    insertTitle(p->right , song);
}
}
void insertTitle(T* song){
 insertTitle(TitleRoot , song);
}


    void insertArtist(BSTNode<T>*& p , T* song){

    if(p==nullptr){
        p= new BSTNode<T>(song);
        return;
    }
    if(song->artist < p->song->artist){
        insertArtist(p->left , song);
    }
    else if (song->artist >= p->song->artist){
        insertArtist(p->right , song);
    }
    }
    void insertArtist(T* song){
    insertArtist(ArtistRoot , song);
    }

void inorderTitle(BSTNode<T>* p){
if( p == nullptr){
    return;
}
inorderTitle(p->left);
cout<<p->song->title<<" - "<<p->song->artist<<endl;
inorderTitle(p->right);
}
void inorderTitle(){
inorderTitle(TitleRoot);
}

void inorderArtist(BSTNode<T>* p){
if(p== nullptr){
    return;
}
inorderArtist(p->left);
cout<<p->song->artist<<" - "<<p->song->title<<endl;
inorderArtist(p->right);
}

void inorderArtist(){
inorderArtist(ArtistRoot);
}

T* findTitle(BSTNode<T>* p , string t){
if (p == nullptr) {
    return nullptr;
}

if (p->song->title == t) {
    return p->song;
}

if (t < p->song->title) {
    return findTitle(p->left, t);
}
else{
return findTitle(p->right, t);
}
}

T* findTitle(string t){
return findTitle(TitleRoot , t);
}

void searchArtist(BSTNode<T>* p, string a, vector<T*>& songs) {
if (p == nullptr) {
    return;
}

searchArtist(p->left, a, songs);

if (p->song->artist == a) {
    songs.push_back(p->song);
}

searchArtist(p->right, a, songs);
}
vector<T*> searchArtist(string a) {
    vector<T*> songs;
    searchArtist(ArtistRoot, a, songs);
    return songs;
}




};

#endif // SONGBST_H_INCLUDED
