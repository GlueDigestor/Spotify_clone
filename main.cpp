#include <iostream>
#include "Song.h"
#include "Playlist.h"
#include "SongTree.h"
#include "SongBST.h"
#include "SongStack.h"
#include "miniaudio.h"
#include "Files.h"
#include "Menu.h"

using namespace std;



// Allow only letters and underscores so usernames map cleanly to filenames
bool isUsernameValid(string username){
if(username.empty()){
    return false;
}
for(int i=0; i<username.size(); i++){
    char c = username[i];
    if((c >= 'A' && c <= 'Z') ||( c>= 'a' && c <= 'z' ) || (c == '_')){
        continue;
    }
    else{
        return false;
    }
}
return true;
}

int main()
{
int activeplaylist = -1;
int SongNum = 14;
Song library[SongNum];
// Load songs from Songs.txt and index them into the search BST
if (!loadSongs(library, SongNum)) {
    cout << "Failed to load Songs.txt. Make sure the file exists next to the program." << endl;
    return 1;
}

Playlist<Song> myplaylist[10];
int playlistCount = 0;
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
do{
cout << "Enter your username: ";
getline(cin, username);
 if(!isUsernameValid(username)){
  cout << "Use only letters, numbers, or underscores." << endl;
}
}while(!isUsernameValid(username));

cout<<endl;
cout<<"Welcome,"<<username<<"!"<<endl;
if (loadUserData(username, myplaylist, playlistCount, library, SongNum)) {
cout << "Your saved data has been loaded!" << endl;
}
else {
cout << "Welcome! Starting a new profile." << endl;
}
int choice;
cout<<endl;
do {
cout << "1. Playlist Options" << endl;
cout << "2. Song Options" << endl;
cout << "3. Search Options" << endl;
cout << "4. Library Options"<<endl;
cout << "0. Exit" << endl;

cout << "Enter your choice: ";
choice = Validate();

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
libraryOptions(library , SongNum);
break;
}
case 0:
cout << "Goodbye!" << endl;
break;
default:
cout << "Invalid choice!" << endl;
}

} while (choice != 0);

// Save playlists and updated play counts before shutting down audio
saveUserData(username, myplaylist, playlistCount);
saveSongs(library, SongNum);
shutdownAudio();
return 0;
}
