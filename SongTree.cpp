
#include "SongTree.h"

template<class T>
TreeNode<T>::TreeNode(T* s) {
    song = s;
    left = nullptr;
    right = nullptr;
}


template<class T>
SongTree<T>::SongTree() {
    root = nullptr;
}


// Insert level-by-level (BFS) to keep the tree balanced
template<class T>
void SongTree<T>::insert(T* song) {

TreeNode<T>* p = new TreeNode<T>(song);

if (root == nullptr) {
    root = p;
    return;
}

queue<TreeNode<T>*> q;
q.push(root);

while (!q.empty()) {

TreeNode<T>* current = q.front();
q.pop();

if (current->left == nullptr) {
    current->left = p;
        return;
}
else {
    q.push(current->left);
}

if (current->right == nullptr) {
    current->right = p;
return;
    }
else {
q.push(current->right);
}
}
}


// Tree traversals below produce different shuffle orders
template<class T>
void SongTree<T>::preorder(TreeNode<T>* p, vector<T*>& songs) {

if (p == nullptr) {
    return;
}

songs.push_back(p->song);

preorder(p->left, songs);
preorder(p->right, songs);
}

template<class T>
vector<T*> SongTree<T>::preorder() {
vector<T*> songs;
preorder(root, songs);
return songs;
}

template<class T>
void SongTree<T>::inorder(TreeNode<T>* p, vector<T*>& songs) {

if (p == nullptr) {
    return;
}

inorder(p->left, songs);

songs.push_back(p->song);

inorder(p->right, songs);
}

template<class T>
vector<T*> SongTree<T>::inorder() {
vector<T*> songs;
inorder(root, songs);
return songs;
}


template<class T>
void SongTree<T>::postorder(TreeNode<T>* p, vector<T*>& songs) {

if (p == nullptr) {
    return;
}

postorder(p->left, songs);
postorder(p->right, songs);
songs.push_back(p->song);
}

template<class T>
vector<T*> SongTree<T>::postorder() {
vector<T*> songs;
postorder(root, songs);
return songs;
}


template<class T>
void SongTree<T>::destroyTree(TreeNode<T>* p) {

if (p == nullptr) {
    return;
}

destroyTree(p->left);
destroyTree(p->right);

delete p;
}

template<class T>
SongTree<T>::~SongTree() {
    destroyTree(root);
}

template class SongTree<Song>;
