#ifndef SONGTREE_H_INCLUDED
#define SONGTREE_H_INCLUDED
#include "Song.h"
#include <queue>
#include <vector>
using namespace std;

template <class T>
struct TreeNode{
T* song;
TreeNode<T>* left;
TreeNode<T>* right;

TreeNode(T* s){
song =s;
left = nullptr;
right = nullptr;
}
};

template <class T>
class SongTree{
private:
    TreeNode<T>* root;
public:
    SongTree(){
    root = nullptr;
    }

void insert(T* song){
 TreeNode<T>* p = new TreeNode(song);

 if(root == nullptr){
    root = p;
    return;
 }
 queue<TreeNode<T>*> q;
 q.push(root);

 while(!q.empty()){
    TreeNode<T>* current = q.front();
    q.pop();

    if(current->left == nullptr){
        current->left = p;
        return;
    }
    else{
        q.push(current->left);
    }
    if(current->right == nullptr){
        current->right = p;
        return;
    }
    else{
        q.push(current->right);
    }
 }
}

void preorder(TreeNode<T>* p , vector<T*>& songs){
    if(p == nullptr){
        return;
    }

 songs.push_back(p->song);
preorder(p->left , songs);
preorder(p->right , songs);
}

vector<T*> preorder() {
    vector<T*> songs;
    preorder(root, songs);
    return songs;
}

void inorder(TreeNode<T>* p , vector<T*>& songs){
if(p == nullptr){
    return;
}
inorder(p->left , songs);
songs.push_back(p->song);
inorder(p->right, songs);
}
vector<T*> inorder(){
vector<T*> songs;
inorder(root, songs);
return songs;
}

void postorder(TreeNode<T>* p , vector<T*>& songs){
if(p== nullptr){
    return;
}
postorder(p->left , songs);
postorder(p->right, songs);
songs.push_back(p->song);
}

vector<T*> postorder(){
vector<T*> songs;
postorder(root , songs);
return songs;
}

void destroyTree(TreeNode<T>* p){
if(p== nullptr){
    return;
}
destroyTree(p->left);
destroyTree(p->right);
delete p;
}

~SongTree(){
destroyTree(root);
}

};

#endif // SONGTREE_H_INCLUDED
