#include <iostream>
#include "Song.h"
#include "Playlist.h"
#include "SongTree.h"
#include "SongBST.h"
#include "SongStack.h"
#include "miniaudio.h"

using namespace std;


void playlistOptions(Playlist<Song> myPlaylist[],int& activeplayist ,int& playlistCount , Song library[], int SongNum);
void songOptions(Playlist<Song> myPlaylist[],int activeplaylist , SongStack<Song>& RecentlyPlayed , Song library[] , int SongNum);
void searchOptions(SongBST<Song>& searchtree, SongStack<Song>& SearchHistory);
void favoritesOptions(Playlist<Song>& Favorites, Song library[], int SongNum);

int main()
{
int activeplaylist = -1;
int SongNum = 14;
Song library[SongNum]={{1 , "No One Noticed" , "The Marias" , 1350017178 ,"MP3s/The Marías - No One Noticed.mp3"},
                {2 , "The Corner" , "MINOVA" , 429028,"MP3s/The Corner.mp3" },
                {3 , "For the First Time" , "Mac DeMarco" , 1090642983,"MP3s/For the First Time.mp3"},
                {4 , "Chamber Of Reflection" , "Mac DeMarco" , 1252570875 , "MP3s/Chamber Of Reflection.mp3"},
                {5 , "Not allowed" , "TV Girl" , 1403815314 , "MP3s/Tv Girl - Not Allowed.mp3"},
                {6 , "Hotel California" , "Eagles" , 2427794353 , "MP3s/Eagles - Hotel California (Official Audio).mp3"},
                {7 , "Be My Baby" , "The Ronettes" , 1082410317 , "MP3s/The Ronettes - Be My Baby (Official Audio).mp3"},
                {8 , "The Rubberband Man" , "The Spinners" , 226027786 ,"MP3s/The Rubberband Man.mp3"},
                {9 , "Banana Pancakes" ,"Jack Johnson" , 785435380 , "MP3s/Banana Pancakes.mp3"},
                {10 , "Dream A Little Dream of Me", "Doris Day" ,52876408 , "MP3s/Doris Day - Dream A Little Dream of Me.mp3" },
                {11, "Baby Come Home 2 / Valentine" , "The Neighbourhood" ,273923606 , "MP3s/The Neighbourhood - Baby Came Home 2 Valentines.mp3"},
                {12, "Champagne Coast" , "Blood Orange" , 733632810 , "MP3s/Blood Orange - Champagne Coast.mp3"},
                {13, "Chariot" , "Beach House",14469553, "MP3s/Beach House - Chariot.mp3"},
                {14, "Let Down (Remastered)" ,"Radio Head" , 1051616396, "MP3s/Let Down (Remastered).mp3"}};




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


shutdownAudio();
return 0;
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
cout<<"6. Display Library"<<endl;
cout <<"7. Count Songs"<<endl;
cout <<"8. Rename playlist"<<endl;
cout<<"9. Delete playlist"<<endl;
cout<<"10. Display total playlist duration"<<endl;
cout<<"11. Remove duplicate songs"<<endl;
cout << "0. Back to Main Menu\n";
cout << "======================================\n";
cout << "Enter choice: ";
cin >> choice;

switch (choice) {
case 1:{
string playlistName;
if(playlistCount == 10){
    cout<<"Maximum number of playlists reached"<<endl;
    break;
}
cout<<"Enter playlist name"<<endl;
cin.ignore();
getline(cin , playlistName);
myPlaylist[playlistCount++].editPlaylistName(playlistName);
cout<<"Playlist created "<<endl;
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
cin >> playlistchoice;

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
cin >> ID;

Song* selectedSong = findSongByID(library, SongNum, ID);

if(selectedSong != nullptr){
if(myPlaylist[activeplaylist].SongCount()== 0){
myPlaylist[activeplaylist].addSongBack(selectedSong);
}
else if(myPlaylist[activeplaylist].SongCount()!= 0){
  cout<<"Current playlist:"<<endl;
 myPlaylist[activeplaylist].displayPlaylist();
 int pos;
cout<<"Which position do you want to put the song at"<<endl;
cin>>pos;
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
cin >> ID;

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
cout<<"Latest hits:"<<endl;
displayLibrary(library , SongNum);
break;
}
case 7:{
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
}
cout<<myPlaylist[activeplaylist].SongCount();
break;
}

case 8:{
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
cin>> renamechoice;

if(renamechoice < 1 || renamechoice > playlistCount){
    cout<<"invalid playlist"<<endl;
    break;
}
string newname;
cout<<"Enter the new playlist name: "<<endl;
cin.ignore();
getline(cin , newname);
myPlaylist[renamechoice-1].editPlaylistName(newname);
cout<<"Playlist renamed sucessfully"<<endl;

break;
}

case 9:{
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
cin>>deletechoice;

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

cout<<"Playlist deleted sucessfully"<<endl;
break;
}

case 10:{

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
case 11:{
if(activeplaylist == -1){
  cout<<"Please select a playlist first"<<endl;
  break;
}
myPlaylist[activeplaylist].removeDuplicates();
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
cout << "7. Display top 5 songs"<<endl;
cout << "0. Back to Main Menu"<<endl;
cout << "==================================\n";
cout << "Enter choice: "<<endl;

cin >> choice;

switch (choice) {
case 1: {
if (activeplaylist == -1) {
    cout << "Please select a playlist first" << endl;
    return;
}
shuffleMode = false;
shuffleIndex = -1;
shuffledSongs.clear();

    if (myPlaylist[activeplaylist].SongCount() == 0) {
cout << "Your playlist is empty"<<endl;
    break;
}

Song* song = myPlaylist[activeplaylist].setCurrentSong(
    myPlaylist[activeplaylist].getFirstSongID()
);

startSong(song, RecentlyPlayed);
break;
}

case 2: {
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
return;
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
    return;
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
    return;
}
pauseSong();
break;
}

case 5: {
if (activeplaylist == -1) {
cout << "Please select a playlist first" << endl;
return;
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
cin>> shuffleChoice;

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
case 7: {

Song sortedLibrary[SongNum];

for (int i = 0; i < SongNum; i++) {
    sortedLibrary[i] = library[i];
}
// Selection sort (descending order)
for (int i = 0; i < SongNum - 1; i++) {

int maxIndex = i;
for (int j = i + 1; j < SongNum; j++) {
if (sortedLibrary[j].plays > sortedLibrary[maxIndex].plays) {
    maxIndex = j;
}
}

Song temp = sortedLibrary[i];
sortedLibrary[i] = sortedLibrary[maxIndex];
sortedLibrary[maxIndex] = temp;
}

cout << "\n===== TOP 5 MOST PLAYED SONGS =====" << endl;

for (int i = 0; i < 5; i++) {

cout << i + 1 << ". "<< sortedLibrary[i].title<< " | Plays: " << sortedLibrary[i].plays<< endl;
}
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

cin >> Searchchoice;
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
        SearchHistory.push(foundsong);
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
SearchHistory.push(foundSongs[i]);
    }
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


void favoritesOptions(Playlist<Song>& Favorites, Song library[], int SongNum) {
int choice;
do {
cout << "\n===== FAVORITES OPTIONS =====" << endl;
cout << "1. Add Song to Favorites" << endl;
cout << "2. Display Favorites" << endl;
cout << "3. Remove Song from Favorites" << endl;
cout << "0. Back to Main Menu" << endl;
cout << "Enter your choice: ";
cin >> choice;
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
cin >> ID;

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
cin >> ID;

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

