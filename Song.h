#ifndef SONG_H_INCLUDED
#define SONG_H_INCLUDED
#include "Song.h"
#include "SongStack.h"
#include "miniaudio.h"
using namespace std;

template <class T>
class SongStack;

struct Song{
int ID;
string title;
string artist;
long long int plays;
string filePath;
};

void displayLibrary(Song library[] , int size);
Song* findSongByID(Song Library[] , int size , int TargetID);
void sortMostToLeast(Song library[], int size);
void sortLeastToMost(Song library[], int size);
void playSong(Song* song, SongStack<Song>& RecentlyPlayed);
void initializeAudio();
void shutdownAudio();
void startSong(Song* song , SongStack<Song>& RecentlyPlayed);
bool hasSongEnded();
void pauseSong();
int getSongDuration(string filePath);
bool isAudioLoaded();
bool isAudioPaused();
void setAudioVolume(float volume);
void getAudioTimes(float& cursorSec, float& lengthSec);

#endif // SONG_H_INCLUDED
