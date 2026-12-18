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
    head->next =head;
    head->prev = tail;
}
 else{
    p->next = head;
    p->prev = tail;
    head->prev = p;
    tail->next = p;
    head =p;
 }
 size++;
cout<<"Song successfully added"<<endl;


}

void addSongBack(T* song){
Node<T>* p = new Node(song);
if(head == nullptr){
    head = tail = p;
 head->next = head;
 head->prev = tail;
}
else{
 p->prev = tail;
 p->next = head;

 tail->next =p;
 head->prev =p;
 tail = p;
}
 size++;
 cout<<"Song successfully added"<<endl;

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
  Node<T>* temp = new Node(song);
  temp->next = p->next;
  temp->prev = p;
  p->next->prev = temp;
  p->next = temp;
  size++;
  cout<<"Song successfully added"<<endl;
}
void displayPlaylist(){
if(head == nullptr){
    cout<<"Playlist is empty"<<endl;
    return;
}
Node<T>* p = head;
do{
cout << "ID: " << p->song->ID << endl;
cout << "Title: " << p->song->title << endl;
cout << "Artist: " << p->song->artist << endl;
cout << "Plays: " << p->song->plays << endl;
cout << "-------------------" << endl;

p = p->next;
}while(p != head);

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
do{
    if(p->song->ID == ID){
        break;
    }
    p=p->next;
}while (p!= head);

if(p->song->ID != ID){
    cout<<"Song doesn't exist"<<endl;
    return;
}
if(head == tail){
    head = tail =nullptr;
}
else if(p==head){
    head = head->next;
    head->prev = tail;
    tail->next  = head;
}
else if(p == tail){
    tail = tail->prev;
    tail->next = head;
    head->prev = tail;
}
else{
    p->prev->next =p->next;
    p->next->prev =p->prev;
}
if(current == p){
    current == nullptr;
}
delete p;
size--;
cout<<"Song deleted successfully"<<endl;
}

void buildTree(SongTree<T>& tree){
Node<T>* p = head;
if(head == nullptr){
    return;
}
do{
 tree.insert(p->song);
 p=p->next;

}while (p!=head);
}

T* setCurrentSong(int ID) {
Node<T>* p = head;

do{
if(p->song->ID == ID){
    current = p;
    return current->song;
}

}while (p != head);

return nullptr;
}
T* nextSong() {
if (head == nullptr) {
return nullptr;
}

if (current == nullptr) {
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

if (current == nullptr) {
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

bool containsSong(int ID) { // used in fav list
if (head == nullptr) {
    return false;
}

Node<T>* p = head;
do {
    if (p->song->ID == ID) {
    return true;
}

p = p->next;

} while (p != head);

return false;
}

double getTotalDuration(){
if(head == nullptr){
    return 0;
}
double totalduration =0;
Node<T>* p =head;

do{
    totalduration +=getSongDuration(p->song->filePath);
    p=p->next;
}while(p != head);
return totalduration;
}

void removeDuplicates(){
if(head == nullptr || head == tail){
    cout<<"No duplicates found"<<endl;
    return;
}
Node<T>* p = head;
do{
    Node<T>* q = p->next;
    while(q != head){
        if(q->song->ID == p->song->ID){
            Node<T>* temp = q;
            q=q->next;
           if(temp == tail){
            tail = tail->prev;
            tail->next = head;
            head->prev = tail;
           }
           else{
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
           }
           delete temp;
           size--;
        }
        else{
            q=q->next;
        }
    }

}while(p != head);
cout<<"Duplicate songs removed successfully"<<endl;

}
~Playlist() {
if (head == nullptr) return;

Node<T>* p = head;

do {
Node<T>* temp = p;
p = p->next;
delete temp;
} while (p != head);

    head = nullptr;
    tail = nullptr;
    current = nullptr;
    size = 0;
}

};


#endif // PLAYLIST_H_INCLUDED
