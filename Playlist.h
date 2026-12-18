#ifndef PLAYLIST_H_INCLUDED
#define PLAYLIST_H_INCLUDED
#include "Song.h"
#include "SongTree.h"
using namespace std;
template<class T>
struct Node{
T* song;
Node* next;
Node* prev;

Node(T* s){
song = s;
next =nullptr;
prev = nullptr;
}

};

template <class T>
class Playlist{
private:
Node<T>* head;
Node<T>* tail;
int size;
string name;
Node<T>* current;

public:
Playlist(){
head = nullptr;
tail = nullptr;
size =0;
name = "";
current = nullptr;
}
void editPlaylistName(string n){
name = n;
}
string getPlaylistName(){
return name;
}

void addSongFront(T* Song){
Node<T>* p = new Node(Song);

if(head == nullptr){
    head = tail = p;
    size++;
    cout<<"Song successfully added"<<endl;
}
 else{
    p->next = head;
    head->prev = p;
    head =p;
    size++;
cout<<"Song successfully added"<<endl;

 }
}

void addSongBack(T* song){
Node<T>* p = new Node(song);
if(head == nullptr){
    head = tail = p;
    size++;
    cout<<"Song successfully added"<<endl;
}
else{
 tail->next =p;
 p->prev = tail;
 tail = p;
 size++;
 cout<<"Song successfully added"<<endl;
}
}

void addSongAt(T* song , int location){
if(location < 0 || location > size){
    cout<<"Invalid position"<<endl;
    return;
}
if(head == nullptr || location == 0){
   addSongFront(song);
   return;
}
if(location == size){
    addSongBack(song);
    return;
}

Node<T>* p = head;
  for(int i =0; i<location-1; i++){
    p=p->next;
  }
  if(p == tail){
    addSongBack(song);
    return;
  }
  else{
    Node<T>* temp= new Node(song);
    temp->next = p->next;
    p->next->prev = temp;
    p->next = temp;
    temp->prev = p;
    size++;
    cout<<"Song successfully added"<<endl;
  }
}
void displayPlaylist(){
if(head == nullptr){
    cout<<"Playlist is empty"<<endl;
    return;
}
Node<T>* p = head;
while(p != nullptr){
    cout << "ID: " << p->song->ID << endl;
    cout << "Title: " << p->song->title << endl;
    cout << "Artist: " << p->song->artist << endl;
    cout << "Plays: " << p->song->plays << endl;
    cout << "-------------------" << endl;

    p = p->next;

}

}
int SongCount(){
return size;
}

void deleteSong(int ID){

if(head == nullptr){
    cout<<"Playlist is empty!"<<endl;
    return;
}
Node<T>* p = head;
while(p != nullptr && p->song->ID != ID){
    p=p->next;
}
if(p == nullptr){
    cout<<"Song doesn't exist"<<endl;
    return;
}
if(p== head){
    head=head->next;
  if(head != nullptr){
    head->prev = nullptr;
  }
  else{
    tail = nullptr;
  }
}
else if( p == tail){
    tail = tail->prev;
    tail->next = nullptr;
}
else{
    p->prev->next = p->next;
    p->next->prev = p->prev;
}
if(current == p){
  current = nullptr;
}
delete p;
size--;
cout<<"Song deleted successfully"<<endl;
}

void buildTree(SongTree<T>& tree){
Node<T>* p = head;
while( p != nullptr){
    tree.insert(p->song);
    p=p->next;
}
}

T* setCurrentSong(int ID) {
    Node<T>* p = head;

    while (p != nullptr) {
        if (p->song->ID == ID) {
            current = p;
            return current->song;
        }
        p = p->next;
    }

    return nullptr;
}
T* nextSong() {
    if (head == nullptr) {
        return nullptr;
    }

    if (current == nullptr || current == tail) {
        current = head;
    }
    else {
        current = current->next;
    }

    return current->song;
}
T* previousSong() {
    if (head == nullptr) {
        return nullptr;
    }

    if (current == nullptr || current == head) {
        current = tail;
    }
    else {
        current = current->prev;
    }

    return current->song;
}

int getFirstSongID() {
    if (head == nullptr) {
        return -1;
    }

    return head->song->ID;
}


};


#endif // PLAYLIST_H_INCLUDED
