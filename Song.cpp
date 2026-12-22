#include <iostream>
#include "Song.h"
#include "SongStack.h"
#include "miniaudio.h"

using namespace std;

ma_engine engine;
ma_sound currentSound;
bool soundLoaded = false;
bool soundPaused = false;

void displayLibrary(Song library[] , int size){
for(int i=0; i<size; i++){
  cout << "ID: " << library[i].ID << endl;
  cout << "Title: " << library[i].title << endl;
  cout << "Artist: " << library[i].artist << endl;
  cout << "Plays: " << library[i].plays << endl;
  cout<<"----------------------"<<endl;
}

}
Song* findSongByID(Song Library[] , int size , int TargetID){
for(int i=0; i<size; i++){
    if(Library[i].ID == TargetID){
        return &Library[i];
    }
}
return nullptr;
}

// Insertion sort by play count (most played first)
void sortMostToLeast(Song library[], int size) {
for (int i = 1; i < size; i++) {
    Song key = library[i];
    int j = i - 1;

while (j >= 0 && library[j].plays < key.plays) {
    library[j + 1] = library[j];
        j--;
}

    library[j + 1] = key;
}
}

// Insertion sort by play count (least played first)
void sortLeastToMost(Song library[], int size) {
for (int i = 1; i < size; i++) {
    Song key = library[i];
    int j = i - 1;

    while (j >= 0 && library[j].plays > key.plays) {
        library[j + 1] = library[j];
        j--;
}

    library[j + 1] = key;
    }
}

void initializeAudio() {
    ma_engine_init(NULL, &engine);
}

void shutdownAudio() {
    if (soundLoaded) {
        ma_sound_uninit(&currentSound);
        soundLoaded = false;
    }

    ma_engine_uninit(&engine);
}
void startSong(Song* song , SongStack<Song>& RecentlyPlayed) {
    if (song == nullptr) {
        return;
    }

    // Stop and free any previous audio before loading the new track
    if (soundLoaded) {
        ma_sound_stop(&currentSound);
        ma_sound_uninit(&currentSound);
        soundLoaded = false;
    }

    ma_result result = ma_sound_init_from_file(&engine , song->filePath.c_str(),0,NULL,NULL,&currentSound);


    if (result != MA_SUCCESS) {
        cout << "Failed to load song! Error: " << result << endl;
        return;
    }

    soundLoaded = true;
    soundPaused = false;
    ma_sound_start(&currentSound);

    song->plays++;
    RecentlyPlayed.push(song);

    cout << "Now playing: " << song->title << endl;
}
bool hasSongEnded() {
    if (!soundLoaded) {
        return false;
    }

    return ma_sound_at_end(&currentSound);
}



void pauseSong(){
if(!soundLoaded){
    cout<<"No song is currently playing"<<endl;
    return;
}
if(soundPaused){
    ma_sound_start(&currentSound);
    soundPaused = false;
    cout<<"Song resumed"<<endl;
}
else{
    ma_sound_stop(&currentSound);
    soundPaused= true;
    cout<<"Song paused"<<endl;
}

}

// Temporarily open a decoder to compute the track duration in seconds
int getSongDuration(string filePath) {

    ma_decoder decoder;

    ma_result result = ma_decoder_init_file( filePath.c_str(),nullptr,&decoder);

    if (result != MA_SUCCESS) {
        cout << "Couldn't read audio file: " << filePath << endl;
        return 0;
    }

    ma_uint64 totalFrames;

    ma_result lengthResult = ma_decoder_get_length_in_pcm_frames(&decoder,&totalFrames);

    ma_uint32 sampleRate;

    ma_decoder_get_data_format(&decoder,nullptr,nullptr,&sampleRate,nullptr,0);

    int duration = 0;

    if (lengthResult == MA_SUCCESS && sampleRate > 0) {
        duration = totalFrames / sampleRate;
    }

    ma_decoder_uninit(&decoder);

    return duration;
}

bool isAudioLoaded() {
    return soundLoaded;
}

bool isAudioPaused() {
    return soundPaused;
}

void setAudioVolume(float volume) {
    ma_engine_set_volume(&engine, volume);
}

void getAudioTimes(float& cursorSec, float& lengthSec) {
    cursorSec = 0.0f;
    lengthSec = 0.0f;
    if (!soundLoaded) return;
    ma_sound_get_cursor_in_seconds(&currentSound, &cursorSec);
    ma_sound_get_length_in_seconds(&currentSound, &lengthSec);
}
