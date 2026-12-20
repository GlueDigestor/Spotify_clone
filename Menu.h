#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include "Playlist.h"
#include "SongStack.h"
#include "SongBST.h"

void playlistOptions(Playlist<Song> myPlaylist[], int& activeplaylist,int& playlistCount, Song library[], int SongNum);

void songOptions(Playlist<Song> myPlaylist[], int activeplaylist,SongStack<Song>& RecentlyPlayed, Song library[], int SongNum);

void searchOptions(SongBST<Song>& searchtree, SongStack<Song>& SearchHistory);

void favoritesOptions(Playlist<Song>& Favorites, Song library[], int SongNum);
void libraryOptions(Song library[], int SongNum);

int Validate();

#endif
