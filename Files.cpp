#include "Files.h"
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <vector>

using namespace std;

// Validate digits before calling stoi() so corrupted lines don't crash
bool readNumber(ifstream& file, int& number) {
    string line;

    if (!getline(file, line)) {
        return false;
    }

    if (line.empty()) {
        return false;
    }

    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] < '0' || line[i] > '9') {
            return false;
        }
    }

    try {
        number = stoi(line);
    } catch (...) {
        return false;
    }
    return true;
}

// Add a 1/0 uppercase bitmask so case-insensitive filesystems (Windows) keep profiles separate
string getUserFilename(string username) {
    string filename = username + "_";

    for (size_t i = 0; i < username.length(); i++) {
        if (username[i] >= 'A' && username[i] <= 'Z') {
            filename += '1';
        } else {
            filename += '0';
        }
    }

    return filename + ".txt";
}

bool loadSongs(Song library[], int size) {

ifstream file("Songs.txt");

if (!file.is_open()) {
    cout << "File could not be opened" << endl;
    return false;
}

string line;
int i = 0;

while (i < size && getline(file, line)) {

if (line.empty()){
    continue;
}
stringstream ss(line);
string temp;

// Parse pipe-separated fields: ID|title|artist|plays|filePath
getline(ss, temp, '|');
library[i].ID = stoi(temp);

getline(ss, library[i].title, '|');
getline(ss, library[i].artist, '|');

getline(ss, temp, '|');
library[i].plays = stoll(temp);

getline(ss, library[i].filePath);
i++;
}

file.close();
return i == size;
}

bool saveSongs(Song library[], int size) {

ofstream file("Songs.txt");

if (!file.is_open()) {
    cout << "File could not be opened" << endl;
    return false;
}
    for (int i = 0; i < size; i++) {
        file << library[i].ID << "|"
             << library[i].title << "|"
             << library[i].artist << "|"
             << library[i].plays << "|"
             << library[i].filePath << endl;
    }

    file.close();
    return true;
}
bool saveUserData(string username,Playlist<Song> myPlaylist[],int playlistCount){
ofstream file(getUserFilename(username));
if(!file.is_open()){
    cout<<"Couldn't save user data"<<endl;
    return false;
}
file<<playlistCount<<endl;
for(int i=0; i<playlistCount; i++){
    file<<myPlaylist[i].getPlaylistName()<<endl;

vector<int> IDs;
myPlaylist[i].getSongIDs(IDs);

file<<IDs.size()<<endl;
for(int j =0; j<IDs.size(); j++){
    file<<IDs[j] <<endl;
}
}
file.close();
return true;
}
bool loadUserData(string username,Playlist<Song> myPlaylist[],int& playlistCount,Song library[],int SongNum){
ifstream file(getUserFilename(username));
if (!file.is_open()) {
   return false;
}

// Validate playlist count, song counts, and IDs in case the profile file is empty or corrupted
if (!readNumber(file, playlistCount)) {
    cout << "Corrupted or empty file" << endl;
    playlistCount = 0;
    return false;
}
if (playlistCount > 10) {
    cout << "Invalid playlist count" << endl;
    playlistCount = 0;
    return false;
}

for (int i = 0; i < playlistCount; i++) {
    string playlistname;
    if (!getline(file, playlistname)) {
        cout << "Corrupted or empty file" << endl;
        for (int p = 0; p <= i; p++) {
            myPlaylist[p].clear();
            myPlaylist[p].editPlaylistName("");
        }
        playlistCount = 0;
        return false;
    }
    myPlaylist[i].editPlaylistName(playlistname);

    int songcount;
    if (!readNumber(file, songcount)) {
        cout << "Invalid song count" << endl;
        for (int p = 0; p <= i; p++) {
            myPlaylist[p].clear();
            myPlaylist[p].editPlaylistName("");
        }
        playlistCount = 0;
        return false;
    }

    for (int j = 0; j < songcount; j++) {
        int ID;
        if (!readNumber(file, ID)) {
            cout << "Invalid song ID" << endl;
            for (int p = 0; p <= i; p++) {
                myPlaylist[p].clear();
                myPlaylist[p].editPlaylistName("");
            }
            playlistCount = 0;
            return false;
        }

        for (int k = 0; k < SongNum; k++) {
            if (library[k].ID == ID) {
                myPlaylist[i].addSongBack(&library[k]);
                break;
            }
        }
    }
}
file.close();
return true;
}
