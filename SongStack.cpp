#include "SongStack.h"

template<class T>
StackNode<T>::StackNode(T* s) {
    song = s;
    next = nullptr;
    searched = "";
}

template<class T>
SongStack<T>::SongStack() {
    top = nullptr;
}

template<class T>
void SongStack<T>::push(T* song) {

StackNode<T>* p = new StackNode<T>(song);
p->next = top;
top = p;
}
template <class T>
void SongStack<T>::push(string s){
StackNode<T>* p = new StackNode<T>(nullptr);
p->searched = s;
p->next = top;
top=p;
}

template<class T>
void SongStack<T>::pop() {
if (top == nullptr) {
    return;
}

StackNode<T>* p = top;
top = top->next;

delete p;
}

template<class T>
StackNode<T>* SongStack<T>::peek() {
    return top;
}


template<class T>
void SongStack<T>::displaySearchHistory() {

if (top == nullptr) {
    cout << "Search history is empty" << endl;
    return;
}

StackNode<T>* p = top;

while (p != nullptr) {
    cout << p->searched << endl;
    p = p->next;
}
}

template<class T>
void SongStack<T>::displayRecentlyPlayed() {

if (top == nullptr) {
    cout << "No song played yet" << endl;
    return;
}

StackNode<T>* p = top;

while (p != nullptr) {
    cout << p->song->title <<" by " << p->song->artist<< endl;
    p = p->next;
}
}

template<class T>
void SongStack<T>::lastPlayed() {

if (top == nullptr) {
    cout << "No song played yet" << endl;
    return;
}

StackNode<T>* p = top;

cout << "Last played: " << p->song->title;
}

template<class T>
vector<T*> SongStack<T>::toSongVector() {
    vector<T*> items;
    StackNode<T>* p = top;
    while (p != nullptr) {
        if (p->song != nullptr) items.push_back(p->song);
        p = p->next;
    }
    return items;
}

template<class T>
vector<string> SongStack<T>::toStringVector() {
    vector<string> items;
    StackNode<T>* p = top;
    while (p != nullptr) {
        if (!p->searched.empty()) items.push_back(p->searched);
        p = p->next;
    }
    return items;
}

template<class T>
SongStack<T>::~SongStack() {

while (top != nullptr) {
    StackNode<T>* p = top;
    top = top->next;
    delete p;
}
}

template class SongStack<Song>;
