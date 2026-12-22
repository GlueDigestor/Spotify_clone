#ifndef FILES_H_INCLUDED
#define FILES_H_INCLUDED
#include <fstream>
#include "Song.h"
#include "Playlist.h"
bool loadSongs(Song library[], int size);
bool saveSongs(Song library[], int size);
bool saveUserData(string username,Playlist<Song> myPlaylist[],int playlistCount);
bool loadUserData(string username,Playlist<Song> myPlaylist[],int& playlistCount,Song library[],int SongNum);
string getUserFilename(string username);
bool readNumber(ifstream& file, int& number);
#endif // FILES_H_INCLUDED
