#ifndef SEARCHHISTORY_H_INCLUDED
#define SEARCHHISTORY_H_INCLUDED
#include "Song.h"
using namespace std;
template <class T>
struct StackNode{
T* song;
StackNode<T>* next;

StackNode(T* s){
song =s;
next =nullptr;
}
};

template <class T>
class SongStack{
private:
StackNode<T>* top;

public:
SongStack(){
    top = nullptr;
}

void push(T* song){
StackNode<T>* p = new StackNode(song);

p->next= top;
top = p;
}

void pop(){
if(top == nullptr){
    return;
}
StackNode<T>* p=top;
top=top->next;
delete p;
}

StackNode<T>* peek(){
return top;
}
void displaySearchHistory(){
if(top == nullptr){
    cout<<"Search history is empty"<<endl;
    return;
}
StackNode<T>* p = top;
while( p!= nullptr){
    cout<<p->song->title<<endl;
    p=p->next;
}
}

void displayRecentlyPlayed(){
if(top == nullptr){
    cout<<"No song played yet"<<endl;
    return;
}
StackNode<T>* p = top;
while( p != nullptr){
    cout<<p->song->title<<endl;
    p=p->next;
}
}

void lastPlayed(){
if(top == nullptr){
    cout<<"No song played yet"<<endl;
    return;
}
StackNode<T>* p = top;
cout<<"Last played: "<<p->song->title;

}

};

#endif // SEARCHHISTORY_H_INCLUDED
