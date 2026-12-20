#include "Playlist.h"

template<class T>
Playlist<T>::Playlist() {
    head = nullptr;
    tail = nullptr;
    size = 0;
    name = "";
    current = nullptr;
}

template<class T>
void Playlist<T>::editPlaylistName(string n) {
    name = n;
}

template<class T>
string Playlist<T>::getPlaylistName() {
return name;
}

template<class T>
void Playlist<T>::addSongFront(T* song) {
    Node<T>* p = new Node<T>(song);

if (head == nullptr) {
    head = tail = p;
head->next = head;
    head->prev = tail;
}
else {
    p->next = head;
    p->prev = tail;
    head->prev = p;
    tail->next = p;
    head = p;
}
size++;
cout << "Song successfully added" << endl;
}

template<class T>
void Playlist<T>::addSongBack(T* song) {
    Node<T>* p = new Node<T>(song);

if (head == nullptr) {
head = tail = p;
head->next = head;
head->prev = tail;
}
else {
    p->prev = tail;
    p->next = head;

    tail->next = p;
    head->prev = p;
    tail = p;
}

size++;

}

template<class T>
void Playlist<T>::addSongAt(T* song, int location) {
    if (location < 0 || location > size) {
    cout << "Invalid position" << endl;
    return;
}

if (head == nullptr || location == 0) {
    addSongFront(song);
    return;
}

if (location == size) {
    addSongBack(song);
    return;
}

Node<T>* p = head;

for (int i = 0; i < location - 1; i++) {
    p = p->next;
}

Node<T>* temp = new Node<T>(song);

temp->next = p->next;
temp->prev = p;
p->next->prev = temp;
p->next = temp;
size++;
cout << "Song successfully added" << endl;
}

template<class T>
void Playlist<T>::displayPlaylist() {
if (head == nullptr) {
cout << "Playlist is empty" << endl;
return;
}

Node<T>* p = head;
do {
cout << "ID: " << p->song->ID << endl;
cout << "Title: " << p->song->title << endl;
cout << "Artist: " << p->song->artist << endl;
cout << "Plays: " << p->song->plays << endl;
cout << "-------------------" << endl;

p = p->next;

} while (p != head);
}

template<class T>
int Playlist<T>::SongCount() {
    return size;
}

template<class T>
void Playlist<T>::deleteSong(int ID) {
    if (head == nullptr) {
cout << "Playlist is empty!" << endl;
return;
}

Node<T>* p = head;

do {
    if (p->song->ID == ID) {
        break;
}

    p = p->next;

} while (p != head);

if (p->song->ID != ID) {
cout << "Song doesn't exist" << endl;
    return;
}

if (head == tail) {
    head = tail = nullptr;
}
else if (p == head) {
    head = head->next;
    head->prev = tail;
    tail->next = head;
    }
else if (p == tail) {
    tail = tail->prev;
    tail->next = head;
    head->prev = tail;
}
else {
    p->prev->next = p->next;
    p->next->prev = p->prev;
}

if (current == p) {
    current = nullptr;
}

delete p;
size--;

cout << "Song deleted successfully" << endl;
}


template<class T>
void Playlist<T>::buildTree(SongTree<T>& tree) {
if (head == nullptr) {
        return;
}

Node<T>* p = head;

do {
    tree.insert(p->song);
    p = p->next;

} while (p != head);
}

template<class T>
T* Playlist<T>::setCurrentSong(int ID) {
if (head == nullptr) {
        return nullptr;
}

Node<T>* p = head;

do {
    if (p->song->ID == ID) {
        current = p;
        return current->song;
}

    p = p->next;
} while (p != head);

return nullptr;
}


template<class T>
T* Playlist<T>::nextSong() {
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

template<class T>
T* Playlist<T>::previousSong() {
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

template<class T>
int Playlist<T>::getFirstSongID() {
if (head == nullptr) {
        return -1;
}

return head->song->ID;
}


template<class T>
bool Playlist<T>::containsSong(int ID) {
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


template<class T>
double Playlist<T>::getTotalDuration() {
if (head == nullptr) {
return 0;
}

double totalDuration = 0;
Node<T>* p = head;

do {
    totalDuration += getSongDuration(p->song->filePath);
    p = p->next;

} while (p != head);

return totalDuration;
}

template<class T>
bool Playlist<T>::removeDuplicates() {
bool removed = false;
if (head == nullptr || head == tail) {
    return false;
}

Node<T>* p = head;

do {
    Node<T>* q = p->next;

while (q != head) {
    if (q->song->ID == p->song->ID) {
        Node<T>* temp = q;
        q = q->next;

        if (temp == tail) {
            tail = tail->prev;
            tail->next = head;
            head->prev = tail;
            }
            else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
            }

                if (current == temp) {
                    current = nullptr;
                }
                removed = true;
                delete temp;
                size--;
            }
            else {
                q = q->next;
            }
        }

        p = p->next;

    } while (p != head);
return removed;
}

template<class T>
void Playlist<T>::getSongIDs(vector<int>& IDs) {
if (head == nullptr){
    return;
}
Node<T>* p = head;
do {
IDs.push_back(p->song->ID);
    p = p->next;
} while (p != head);
}

template<class T>
vector<T*> Playlist<T>::getSongs() {
    vector<T*> songs;
    if (head == nullptr) return songs;
    Node<T>* p = head;
    do {
        songs.push_back(p->song);
        p = p->next;
    } while (p != head);
    return songs;
}

template<class T>
void Playlist<T>::clear() {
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

template<class T>
Playlist<T>::~Playlist() {
    clear();
}


template class Playlist<Song>;
