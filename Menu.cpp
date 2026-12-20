#ifndef MENU_CPP_INCLUDED
#define MENU_CPP_INCLUDED
#include <iostream>
#include <vector>
#include "Menu.h"
#include "SongTree.h"

using namespace std;

int Validate() {
int choice;

while (!(cin >> choice)) {
    if (cin.eof()) {
        return 0;
    }
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid input"<<endl;
    cout<<"Enter your choice"<<endl;
}

return choice;
}


void playlistOptions(Playlist<Song> myPlaylist[],int& activeplaylist,int& playlistCount, Song library[], int SongNum){
int choice;
do{
cout << "\n========== PLAYLIST OPTIONS ==========\n";
cout <<"1. Create Playlist"<<endl;
cout<<"2. Select Playlist"<<endl;
cout <<"3. Add Song"<<endl;
cout <<"4. Delete Song"<<endl;
cout <<"5. Display Playlist"<<endl;
cout <<"6. Count Songs"<<endl;
cout <<"7. Rename playlist"<<endl;
cout<<"8. Delete playlist"<<endl;
cout<<"9. Display total playlist duration"<<endl;
cout<<"10. Remove duplicate songs"<<endl;
cout << "0. Back to Main Menu\n";
cout << "======================================\n";
cout << "Enter choice: ";
choice = Validate();

switch (choice) {
case 1: {
string playlistName;

if (playlistCount == 10) {
    cout << "Maximum number of playlists reached" << endl;
    break;
}

cout << "Enter playlist name" << endl;
cin.ignore();
getline(cin, playlistName);

myPlaylist[playlistCount].editPlaylistName(playlistName);

cout << "Type 'a' to add all songs, or press Enter to skip: ";

string addAll;
getline(cin, addAll);

if (addAll == "a" || addAll == "A") {
    for (int i = 0; i < SongNum; i++) {
        myPlaylist[playlistCount].addSongBack(&library[i]);
}

cout << "All songs added successfully!" << endl;
}

activeplaylist = playlistCount;
playlistCount++;

cout << "Playlist created!" << endl;
break;
}

case 2:{
if (playlistCount == 0) {
cout << "No playlists created yet!" << endl;
break;
}

for (int i = 0; i < playlistCount; i++) {
cout << i + 1 << ". "<< myPlaylist[i].getPlaylistName() << endl;
}

int playlistchoice;
cout << "Choose a playlist: ";
playlistchoice = Validate();

if (playlistchoice < 1 || playlistchoice > playlistCount) {
cout << "Invalid choice!" << endl;
break;
}

activeplaylist = playlistchoice - 1;
cout << "Selected: "<< myPlaylist[activeplaylist].getPlaylistName() << endl;
break;
}


case 3:{
if (activeplaylist == -1) {
cout << "Please select a playlist first!" << endl;
break;
}

int ID;
cout<<"Latest hits:"<<endl;
displayLibrary(library, SongNum);

cout << "Enter Song ID: ";
ID = Validate();

Song* selectedSong = findSongByID(library, SongNum, ID);

if(selectedSong != nullptr){
if(myPlaylist[activeplaylist].SongCount()== 0){
myPlaylist[activeplaylist].addSongBack(selectedSong);
cout << "Song successfully added" << endl;
}
else if(myPlaylist[activeplaylist].SongCount()!= 0){
  cout<<"Current playlist:"<<endl;
 myPlaylist[activeplaylist].displayPlaylist();
 int pos;
cout<<"Which position do you want to put the song at"<<endl;
pos = Validate();
myPlaylist[activeplaylist].addSongAt(selectedSong , pos-1);
}

}
else{
    cout<<"Song doesn't exist"<<endl;
    break;
}

break;
}
case 4:{
if (activeplaylist == -1) {
    cout << "Please select a playlist first!" << endl;
break;
}

int ID;

if (myPlaylist[activeplaylist].SongCount() == 0) {
cout << "Your playlist is empty!\n";
break;
}
cout<<"Current Playlist: "<<myPlaylist[activeplaylist].getPlaylistName()<<endl;
myPlaylist[activeplaylist].displayPlaylist();

cout << "Enter the ID of the song to delete:"<<endl;
ID = Validate();

myPlaylist[activeplaylist].deleteSong(ID);
break;
}
case 5:{
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
break;
}

cout<<"Current playlist: " <<myPlaylist[activeplaylist].getPlaylistName()<<endl;
myPlaylist[activeplaylist].displayPlaylist();
break;
}

case 6:{
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
break;
}
cout << "Total number of songs: " << myPlaylist[activeplaylist].SongCount() << endl;
break;
}

case 7:{
if(playlistCount == 0){
    cout<<"No playlists available"<<endl;
    break;
}
cout<<"\n===== YOUR PLAYLISTS ====="<<endl;

for(int i =0; i< playlistCount; i++){
    cout<< i+1<<". "<<myPlaylist[i].getPlaylistName()<<endl;
}
int renamechoice;
cout<<"Select the playlist you want to rename"<<endl;
renamechoice = Validate();

if(renamechoice < 1 || renamechoice > playlistCount){
    cout<<"invalid playlist"<<endl;
    break;
}
string newname;
cout<<"Enter the new playlist name: "<<endl;
cin.ignore();
getline(cin , newname);
myPlaylist[renamechoice-1].editPlaylistName(newname);
cout<<"Playlist renamed successfully"<<endl;

break;
}

case 8:{
if (playlistCount == 0) {
cout << "No playlists available!" << endl;
break;
}
cout<<"\n===== YOUR PLAYLISTS ====="<<endl;

for(int i =0; i< playlistCount; i++){
    cout<< i+1<<". "<<myPlaylist[i].getPlaylistName()<<endl;
}
cout<<"Select the playlist you want to delete"<<endl;
int deletechoice;
deletechoice = Validate();

if(deletechoice < 1 || deletechoice > playlistCount){
cout<<"invalid playlist"<<endl;
break;
}
int deleteindex =deletechoice -1;
if(activeplaylist == deleteindex){
    activeplaylist = -1;
}
else if(activeplaylist > deleteindex){
    activeplaylist--;
}


for(int i= deleteindex ; i<playlistCount-1; i++){
    myPlaylist[i] = myPlaylist[i+1];
}
playlistCount--;

cout<<"Playlist deleted successfully"<<endl;
break;
}

case 9:{

if(activeplaylist == -1){
  cout<<"Please select a playlist first"<<endl;
  break;
}
int total = myPlaylist[activeplaylist].getTotalDuration();
int minutes = total/60;
int seconds = total % 60;
cout << "Total Duration: ";
cout << minutes << "m " << seconds << "s" << endl;
break;
}
case 10:{
if(activeplaylist == -1){
  cout<<"Please select a playlist first"<<endl;
  break;
}
if(myPlaylist[activeplaylist].removeDuplicates()){
    cout<<"Removed duplicate songs successfully"<<endl;
}
else{
    cout<<"No duplicate songs found"<<endl;
}
break;
}

case 0:{
break;
}
default:{
    cout << "Invalid choice!\n";
}
}

    } while (choice != 0);
}

void songOptions(Playlist<Song> myPlaylist[],int activeplaylist ,SongStack<Song>& RecentlyPlayed , Song library[] , int SongNum) {

int choice;
vector<Song*> shuffledSongs;
int shuffleIndex = -1;
bool shuffleMode = false;

do {
cout << "\n========== SONG OPTIONS ==========\n";
cout << "1. Play Playlist"<<endl;
cout << "2. Next Song"<<endl;
cout << "3. Previous Song"<<endl;
cout<<"4. Pause / Resume"<<endl;
cout << "5. Shuffle Playlist"<<endl;
cout << "6. Last Played Song"<<endl;
cout<<"7. Recently Played Songs"<<endl;
cout << "0. Back to Main Menu"<<endl;
cout << "==================================\n";
cout << "Enter choice: "<<endl;

choice = Validate();

switch (choice) {
case 1: {
if (activeplaylist == -1) {
    cout << "Please select a playlist first" << endl;
    break;
}
shuffleMode = false;
shuffleIndex = -1;
shuffledSongs.clear();

    if (myPlaylist[activeplaylist].SongCount() == 0) {
cout << "Your playlist is empty"<<endl;
    break;
}

Song* song = myPlaylist[activeplaylist].setCurrentSong(myPlaylist[activeplaylist].getFirstSongID());
cout << "Playing: " << song->title << endl;
startSong(song, RecentlyPlayed);
break;
}

case 2: {
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
break;
}
if(shuffleMode){
shuffleIndex++;
if(shuffleIndex == shuffledSongs.size()){
    shuffleIndex =0;
}
 startSong(shuffledSongs[shuffleIndex] , RecentlyPlayed);
}

 else{
Song* song = myPlaylist[activeplaylist].nextSong();

if (song == nullptr) {
cout << "Your playlist is empty"<<endl;
break;
}
startSong(song, RecentlyPlayed);

 }
 break;
}

case 3: {
if (activeplaylist == -1) {
    cout << "Please select a playlist first" << endl;
    break;
}
if (shuffleMode) {
shuffleIndex--;

if (shuffleIndex < 0) {
shuffleIndex = shuffledSongs.size() - 1;
}

startSong(shuffledSongs[shuffleIndex], RecentlyPlayed);
}
else {
Song* song = myPlaylist[activeplaylist].previousSong();

if (song == nullptr) {
cout << "Your playlist is empty!\n";
break;
}

startSong(song, RecentlyPlayed);
}

break;
}

case 4: {
if (activeplaylist == -1) {
    cout << "Please select a playlist first" << endl;
    break;
}
pauseSong();
break;
}

case 5: {
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
break;
}
if (myPlaylist[activeplaylist].SongCount() == 0) {
    cout << "Your playlist is empty" << endl;
break;
}

SongTree<Song> shuffle;
myPlaylist[activeplaylist].buildTree(shuffle);

cout<<"Which method of shuffle do you want"<<endl;
cout<<"1. preorder"<<endl;
cout<<"2. inorder"<<endl;
cout<<"3. postorder"<<endl;
int shuffleChoice;
shuffleChoice = Validate();

switch(shuffleChoice){
case 1:{
shuffledSongs = shuffle.preorder();
break;
}
case 2:{
shuffledSongs = shuffle.inorder();
break;
}
case 3:{
 shuffledSongs= shuffle.postorder();
break;
}
default:{
cout<<"Invalid choice"<<endl;
break;
}
}

if (!shuffledSongs.empty() && shuffleChoice >= 1 && shuffleChoice <= 3) {
shuffleMode = true;
shuffleIndex = 0;
startSong(shuffledSongs[shuffleIndex], RecentlyPlayed);
}

break;
}

case 6: {
StackNode<Song>* Lastsong = RecentlyPlayed.peek();
if(Lastsong == nullptr){
    cout<<"You haven't played any songs yet"<<endl;
}
else{
    cout<<"Last played song:"<<Lastsong->song->title<<" by "<<Lastsong->song->artist<<endl;
}
break;
}
case 7:{
RecentlyPlayed.displayRecentlyPlayed();
break;
}


case 0:
break;

default:
cout << "Invalid choice!\n";
}

} while (choice != 0);
}

void searchOptions(SongBST<Song>& searchtree, SongStack<Song>& SearchHistory){
int Searchchoice;
do{
cout << "\n===== SEARCH OPTIONS =====" << endl;
cout << "1. Search by Title" << endl;
cout << "2. Search by Artist" << endl;
cout << "3. Display Search History" << endl;
cout << "0. Back to Main Menu" << endl;

cout << "Enter your choice: ";

Searchchoice = Validate();
switch (Searchchoice) {

case 1: {
string title;

cout << "Enter song title: ";
cin.ignore();
getline(cin, title);

Song* foundsong = searchtree.findTitle(title);

if (foundsong == nullptr) {
    cout << "Song doesn't exist!" << endl;
}
else {
cout << "Song found: " << foundsong->title<< " - " << foundsong->artist << endl;
        SearchHistory.push(title);
}

    break;
}

case 2: {
string artist;

cout << "Enter artist name: ";
cin.ignore();
getline(cin, artist);

vector<Song*> foundSongs = searchtree.searchArtist(artist);

if (foundSongs.empty()) {
    cout << "Artist doesn't exist!" << endl;
}
else {
for (int i = 0; i < foundSongs.size(); i++) {
cout << foundSongs[i]->artist << " - "<< foundSongs[i]->title << endl;
    }
SearchHistory.push(artist);
}

break;
}

case 3: {
SearchHistory.displaySearchHistory();
break;
}
case 0:
break;
default:
cout << "Invalid choice!" << endl;
break;
}
} while (Searchchoice != 0);

}

void favoritesOptions(Playlist<Song>& Favorites, Song library[], int SongNum){
int choice;
do {
cout << "\n===== FAVORITES OPTIONS =====" << endl;
cout << "1. Add Song to Favorites" << endl;
cout << "2. Display Favorites" << endl;
cout << "3. Remove Song from Favorites" << endl;
cout << "0. Back to Main Menu" << endl;
cout << "Enter your choice: ";
choice = Validate();
switch (choice) {

case 1: {
int ID;
cout << "\n===== SONG LIBRARY =====" << endl;
for (int i = 0; i < SongNum; i++) {
cout << "ID: " << library[i].ID << endl;
cout << "Title: " << library[i].title << endl;
cout << "Artist: " << library[i].artist << endl;
cout << "-------------------" << endl;
}
cout << "Enter the ID of the song you want to favorite: ";
ID = Validate();

Song* selectedSong = findSongByID(library, SongNum, ID);
if (selectedSong == nullptr) {
cout << "Song doesn't exist!" << endl;
break;
}
if (Favorites.containsSong(ID)) {
cout << "This song is already in Favorites!" << endl;
break;
}
Favorites.addSongBack(selectedSong);
cout << "Added to Favorites successfully!" << endl;
break;
}
case 2: {
Favorites.displayPlaylist();
break;
}
case 3: {
if (Favorites.SongCount() == 0) {
cout << "Your Favorites list is empty!" << endl;
break;
}
Favorites.displayPlaylist();
int ID;
cout << "Enter the ID of the song you want to remove: ";
ID = Validate();

Favorites.deleteSong(ID);
break;
}
case 0:
break;

default:
cout << "Invalid choice!" << endl;
}

} while (choice != 0);
}

void libraryOptions(Song library[], int SongNum) {

int choice;

do {
cout << "\n========== LIBRARY OPTIONS ==========\n";
cout << "1. Display all songs" << endl;
cout << "2. Sort most played to least played" << endl;
cout << "3. Sort least played to most played" << endl;
cout << "0. Back to Main Menu" << endl;
cout << "=====================================\n";
cout << "Enter choice: ";
choice = Validate();

switch (choice){
case 1:{
displayLibrary(library , SongNum);
break;
}
case 2:{
Song sortedLibrary[SongNum];
for(int i=0; i<SongNum; i++){
sortedLibrary[i] = library[i];
}
sortMostToLeast(sortedLibrary , SongNum);
displayLibrary(sortedLibrary , SongNum);
break;
}
case 3:{
Song sortedLibrary[SongNum];
for(int i=0; i<SongNum; i++){
sortedLibrary[i] = library[i];
}
sortLeastToMost(sortedLibrary , SongNum);
displayLibrary(sortedLibrary , SongNum);
break;
}
case 0:{
break;
}

default:{
cout<<"Invalid choice"<<endl;
break;
}

}

}while(choice != 0);
}

#endif // MENU_CPP_INCLUDED
