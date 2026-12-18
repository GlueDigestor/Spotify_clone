#include "Files.h"
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <vector>

using namespace std;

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
bool saveUserData(string username,Playlist<Song> myPlaylist[],int playlistCount,Playlist<Song>& Favorites){
ofstream file(username + ".txt");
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
vector<int> FavoriteIDs;
Favorites.getSongIDs(FavoriteIDs);
file<<FavoriteIDs.size()<<endl;
for(int i=0; i<FavoriteIDs.size(); i++){
    file<< FavoriteIDs[i] <<endl;
}
file.close();
return true;
}
bool loadUserData(string username,Playlist<Song> myPlaylist[],int& playlistCount,Playlist<Song>& Favorites,Song library[],int SongNum){
ifstream file(username + ".txt");
if (!file.is_open()) {
   return false;
}
string line;

getline(file , line);
playlistCount = stoi(line);
for(int i=0; i<playlistCount; i++){
string playlistname;
getline(file , playlistname);
myPlaylist[i].editPlaylistName(playlistname);

getline(file , line);
int songcount = stoi(line);

for(int j=0; j< songcount; j++){
    getline(file , line);
    int ID= stoi(line);

    for(int k=0; k<SongNum; k++){
        if(library[k].ID == ID){
            myPlaylist[i].addSongBack(&library[k]);
            break;
        }
    }
}
}
getline(file , line);
int favoriteCount = stoi(line);
for (int i = 0; i < favoriteCount; i++) {
getline(file, line);
int ID = stoi(line);

for (int j = 0; j < SongNum; j++) {
if (library[j].ID == ID) {
Favorites.addSongBack(&library[j]);
    break;
}
}
}
file.close();
return true;
}
