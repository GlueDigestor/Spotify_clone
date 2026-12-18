#ifndef FILES_H_INCLUDED
#define FILES_H_INCLUDED
#include "Song.h"
#include "Playlist.h"
bool loadSongs(Song library[], int size);
bool saveSongs(Song library[], int size);
bool saveUserData(string username,Playlist<Song> myPlaylist[],int playlistCount,Playlist<Song>& Favorites);
bool loadUserData(string username,Playlist<Song> myPlaylist[],int& playlistCount,Playlist<Song>& Favorites,Song library[],int SongNum);
#endif // FILES_H_INCLUDED
