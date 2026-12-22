#ifndef SONGSTACK_H_INCLUDED
#define SONGSTACK_H_INCLUDED
#include <iostream>
#include <vector>
#include "Song.h"
using namespace std;

template<class T>
struct StackNode {
T* song;
StackNode<T>* next;
string searched;
StackNode(T* s);
};

// Linked-list stack (LIFO) used for recently played tracks and search history
template<class T>
class SongStack {
private:
StackNode<T>* top;
public:
SongStack();
void push(T* song);
void push(string s);
void pop();
StackNode<T>* peek();
void displaySearchHistory();
void displayRecentlyPlayed();
void lastPlayed();
vector<T*> toSongVector();
vector<string> toStringVector();
~SongStack();
};

#endif
