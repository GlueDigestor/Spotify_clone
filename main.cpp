#include <iostream>
#include "Song.h"
#include "Playlist.h"
#include "SongTree.h"
#include "SongBST.h"
#include "SongStack.h"
#include "miniaudio.h"
#include "Files.h"

using namespace std;


void playlistOptions(Playlist<Song> myPlaylist[],int& activeplayist ,int& playlistCount , Song library[], int SongNum);
void songOptions(Playlist<Song> myPlaylist[],int activeplaylist , SongStack<Song>& RecentlyPlayed , Song library[] , int SongNum);
void searchOptions(SongBST<Song>& searchtree, SongStack<Song>& SearchHistory);
void favoritesOptions(Playlist<Song>& Favorites, Song library[], int SongNum);

int main()
{
int activeplaylist = -1;
int SongNum = 14;
Song library[SongNum];
if (!loadSongs(library, SongNum)) {
    return 1;
}

Playlist<Song> myplaylist[10];
int playlistCount = 0;
Playlist<Song> Favorites;
SongBST<Song> searchtree;
SongStack<Song> SearchHistory;
SongStack<Song> RecentlyPlayed;

for(int i=0; i<SongNum; i++){
    searchtree.insertTitle(&library[i]);
    searchtree.insertArtist(&library[i]);
}
initializeAudio();
string username;
cout<<"=================== MP3 PLAYER ==================="<<endl;
cout<<"Enter your username: ";
getline(cin,username);
cout<<endl;
cout<<"Welcome,"<<username<<"!"<<endl;
if (loadUserData(username, myplaylist, playlistCount, Favorites, library, SongNum)) {
cout << "Your saved data has been loaded!" << endl;
}
else {
cout << "Welcome! Starting a new profile." << endl;
}
int choice;

do {
cout << "1. Playlist Options" << endl;
cout << "2. Song Options" << endl;
cout << "3. Search Options" << endl;
cout << "4. Favorites Options"<<endl;
cout << "0. Exit" << endl;

cout << "Enter your choice: ";
cin >> choice;

switch (choice) {
case 1:{
playlistOptions(myplaylist,activeplaylist,playlistCount, library , SongNum);
break;
}
case 2:{
songOptions(myplaylist ,activeplaylist ,RecentlyPlayed ,library , SongNum);
break;
}
case 3:{
searchOptions(searchtree , SearchHistory);
break;
}
case 4:{
favoritesOptions(Favorites , library , SongNum);
break;
}
case 0:
cout << "Goodbye!" << endl;
break;
default:
cout << "Invalid choice!" << endl;
}

} while (choice != 0);

saveUserData(username, myplaylist, playlistCount, Favorites);
saveSongs(library, SongNum);
shutdownAudio();
return 0;
}



