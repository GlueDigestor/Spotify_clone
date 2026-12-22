
#ifndef SONGTREE_H_INCLUDED
#define SONGTREE_H_INCLUDED

#include "Song.h"
#include <queue>
#include <vector>

using namespace std;

template<class T>
struct TreeNode {
T* song;
TreeNode<T>* left;
TreeNode<T>* right;
TreeNode(T* s);
};

// Complete binary tree used to generate shuffled playback orders via traversals
template<class T>
class SongTree {
private:
TreeNode<T>* root;



public:
SongTree();

void insert(T* song);

void preorder(TreeNode<T>* p, vector<T*>& songs);
vector<T*> preorder();

void inorder(TreeNode<T>* p, vector<T*>& songs);
vector<T*> inorder();

void postorder(TreeNode<T>* p, vector<T*>& songs);
vector<T*> postorder();

void destroyTree(TreeNode<T>* p);
~SongTree();
};

#endif
