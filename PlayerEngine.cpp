#include "PlayerEngine.h"
#include "Files.h"
#include <filesystem>

PlayerEngine::PlayerEngine() {
    songsLoaded = loadSongs(library, SONG_NUM);
    if (songsLoaded) {
        for (int i = 0; i < SONG_NUM; i++) {
            searchtree.insertTitle(&library[i]);
            searchtree.insertArtist(&library[i]);
        }
    }
    initializeAudio();
}

PlayerEngine::~PlayerEngine() {
    // Save current user's playlists before switching profiles
    if (!username.empty()) {
        saveAll();
    }
    shutdownAudio();
}

// Allow only letters, numbers, and underscores so usernames map cleanly to filenames
bool PlayerEngine::isUsernameValid(const std::string& name) {
    if (name.empty()) {
        return false;
    }
    for (char c : name) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_') {
            continue;
        }
        return false;
    }
    return true;
}

ActionResult PlayerEngine::login(const std::string& name) {
    if (name.empty()) {
        return {false, "Please enter a username"};
    }
    if (!isUsernameValid(name)) {
        return {false, "Use only letters, numbers, or underscores."};
    }
    // Save current user's playlists before switching profiles
    if (!username.empty()) {
        saveAll();
    }

    for (int i = 0; i < playlistCount; i++) {
        myplaylist[i].clear();
        myplaylist[i].editPlaylistName("");
    }
    playlistCount = 0;
    activeplaylist = -1;
    shuffledSongs.clear();
    shuffleMode = false;
    shuffleIndex = -1;

    username = name;
    bool fileExisted = std::filesystem::exists(getUserFilename(username));
    bool loaded = loadUserData(username, myplaylist, playlistCount, library, SONG_NUM);
    if (playlistCount > 0) {
        activeplaylist = 0;
    }
    if (loaded) {
        return {true, "Welcome back, " + username + "! Saved data loaded."};
    }
    if (fileExisted) {
        return {true, "Profile file for " + username + " was corrupted or empty. Starting fresh."};
    }
    return {true, "Welcome, " + username + "! Starting a new profile."};
}

void PlayerEngine::saveAll() {
    if (!username.empty()) {
        saveUserData(username, myplaylist, playlistCount);
    }
    if (songsLoaded) {
        saveSongs(library, SONG_NUM);
    }
}

ActionResult PlayerEngine::createPlaylist(const std::string& name, bool addAll) {
    if (name.empty()) {
        return {false, "Please enter a playlist name"};
    }
    if (playlistCount >= MAX_PLAYLISTS) {
        return {false, "Maximum number of playlists reached"};
    }

    myplaylist[playlistCount].clear();
    myplaylist[playlistCount].editPlaylistName(name);
    if (addAll) {
        for (int i = 0; i < SONG_NUM; i++) {
            myplaylist[playlistCount].addSongBack(&library[i]);
        }
    }
    activeplaylist = playlistCount;
    playlistCount++;
    saveAll();
    return {true, "Playlist created!"};
}

ActionResult PlayerEngine::selectPlaylist(int index) {
    if (index < 0 || index >= playlistCount) {
        return {false, "Invalid playlist!"};
    }
    activeplaylist = index;
    shuffleMode = false;
    shuffledSongs.clear();
    shuffleIndex = -1;
    return {true, "Selected: " + myplaylist[activeplaylist].getPlaylistName()};
}

ActionResult PlayerEngine::renamePlaylist(int index, const std::string& newName) {
    if (index < 0 || index >= playlistCount) {
        return {false, "Invalid playlist"};
    }
    if (newName.empty()) {
        return {false, "Please enter a new playlist name"};
    }
    myplaylist[index].editPlaylistName(newName);
    saveAll();
    return {true, "Playlist renamed successfully"};
}

ActionResult PlayerEngine::deletePlaylist(int index) {
    if (index < 0 || index >= playlistCount) {
        return {false, "Invalid playlist"};
    }

    // Shift playlists safely without shallow-copying raw Node pointers.
    for (int i = index; i < playlistCount - 1; i++) {
        myplaylist[i].clear();
        myplaylist[i].editPlaylistName(myplaylist[i + 1].getPlaylistName());
        vector<int> ids;
        myplaylist[i + 1].getSongIDs(ids);
        for (int id : ids) {
            Song* s = findSongByID(library, SONG_NUM, id);
            if (s != nullptr) myplaylist[i].addSongBack(s);
        }
    }
    myplaylist[playlistCount - 1].clear();
    myplaylist[playlistCount - 1].editPlaylistName("");
    playlistCount--;

    if (playlistCount == 0) {
        activeplaylist = -1;
    } else if (activeplaylist == index) {
        activeplaylist = (index < playlistCount) ? index : playlistCount - 1;
    } else if (activeplaylist > index) {
        activeplaylist--;
    }

    shuffleMode = false;
    shuffledSongs.clear();
    saveAll();
    return {true, "Playlist deleted successfully"};
}

ActionResult PlayerEngine::addSongToPlaylist(int id, int position) {
    if (activeplaylist == -1) {
        return {false, "Please select a playlist first!"};
    }
    Song* selected = findSongByID(library, SONG_NUM, id);
    if (selected == nullptr) {
        return {false, "Song doesn't exist"};
    }
    if (position >= 0 && position <= myplaylist[activeplaylist].SongCount()) {
        myplaylist[activeplaylist].addSongAt(selected, position);
    } else {
        myplaylist[activeplaylist].addSongBack(selected);
    }
    saveAll();
    return {true, "Song successfully added"};
}

ActionResult PlayerEngine::deleteSongFromPlaylist(int id) {
    if (activeplaylist == -1) {
        return {false, "Please select a playlist first!"};
    }
    if (myplaylist[activeplaylist].SongCount() == 0) {
        return {false, "Playlist is empty!"};
    }
    if (!myplaylist[activeplaylist].containsSong(id)) {
        return {false, "Song doesn't exist"};
    }
    myplaylist[activeplaylist].deleteSong(id);
    saveAll();
    return {true, "Song deleted successfully"};
}

ActionResult PlayerEngine::removeDuplicates() {
    if (activeplaylist == -1) {
        return {false, "Please select a playlist first"};
    }
    if (myplaylist[activeplaylist].removeDuplicates()) {
        saveAll();
        return {true, "Removed duplicate songs successfully"};
    }
    return {false, "No duplicate songs found"};
}

double PlayerEngine::getActivePlaylistDuration() {
    if (activeplaylist == -1) return 0.0;
    return myplaylist[activeplaylist].getTotalDuration();
}

ActionResult PlayerEngine::playSongById(int id) {
    Song* song = findSongByID(library, SONG_NUM, id);
    if (song == nullptr) {
        return {false, "Song doesn't exist"};
    }
    shuffleMode = false;
    if (activeplaylist != -1) {
        myplaylist[activeplaylist].setCurrentSong(id);
    }
    startSong(song, recentlyPlayed);
    saveSongs(library, SONG_NUM);
    return {true, "Now playing: " + song->title};
}

ActionResult PlayerEngine::playActivePlaylist() {
    if (activeplaylist == -1) {
        return {false, "Please select a playlist first"};
    }
    if (myplaylist[activeplaylist].SongCount() == 0) {
        return {false, "Your playlist is empty"};
    }
    shuffleMode = false;
    shuffleIndex = -1;
    shuffledSongs.clear();

    Song* song = myplaylist[activeplaylist].setCurrentSong(myplaylist[activeplaylist].getFirstSongID());
    if (song == nullptr) {
        return {false, "Your playlist is empty"};
    }
    startSong(song, recentlyPlayed);
    saveSongs(library, SONG_NUM);
    return {true, "Now playing: " + song->title};
}

ActionResult PlayerEngine::nextSong() {
    if (shuffleMode && !shuffledSongs.empty()) {
        shuffleIndex = (shuffleIndex + 1) % static_cast<int>(shuffledSongs.size());
        Song* s = shuffledSongs[shuffleIndex];
        startSong(s, recentlyPlayed);
        saveSongs(library, SONG_NUM);
        return {true, "Now playing: " + s->title};
    }
    if (activeplaylist != -1 && myplaylist[activeplaylist].SongCount() > 0) {
        Song* s = myplaylist[activeplaylist].nextSong();
        if (s != nullptr) {
            startSong(s, recentlyPlayed);
            saveSongs(library, SONG_NUM);
            return {true, "Now playing: " + s->title};
        }
    }
    StackNode<Song>* last = recentlyPlayed.peek();
    int nextIdx = 0;
    if (last != nullptr && last->song != nullptr) {
        for (int i = 0; i < SONG_NUM; i++) {
            if (library[i].ID == last->song->ID) {
                nextIdx = (i + 1) % SONG_NUM;
                break;
            }
        }
    }
    startSong(&library[nextIdx], recentlyPlayed);
    saveSongs(library, SONG_NUM);
    return {true, "Now playing: " + library[nextIdx].title};
}

ActionResult PlayerEngine::prevSong() {
    if (shuffleMode && !shuffledSongs.empty()) {
        shuffleIndex--;
        if (shuffleIndex < 0) shuffleIndex = static_cast<int>(shuffledSongs.size()) - 1;
        Song* s = shuffledSongs[shuffleIndex];
        startSong(s, recentlyPlayed);
        saveSongs(library, SONG_NUM);
        return {true, "Now playing: " + s->title};
    }
    if (activeplaylist != -1 && myplaylist[activeplaylist].SongCount() > 0) {
        Song* s = myplaylist[activeplaylist].previousSong();
        if (s != nullptr) {
            startSong(s, recentlyPlayed);
            saveSongs(library, SONG_NUM);
            return {true, "Now playing: " + s->title};
        }
    }
    StackNode<Song>* last = recentlyPlayed.peek();
    int prevIdx = 0;
    if (last != nullptr && last->song != nullptr) {
        for (int i = 0; i < SONG_NUM; i++) {
            if (library[i].ID == last->song->ID) {
                prevIdx = (i - 1 + SONG_NUM) % SONG_NUM;
                break;
            }
        }
    }
    startSong(&library[prevIdx], recentlyPlayed);
    saveSongs(library, SONG_NUM);
    return {true, "Now playing: " + library[prevIdx].title};
}

ActionResult PlayerEngine::togglePause() {
    if (!isAudioLoaded()) {
        return {false, "No song is currently playing"};
    }
    pauseSong();
    return {true, isAudioPaused() ? "Song paused" : "Song resumed"};
}

// Auto-advance to the next track once the current song finishes playing
ActionResult PlayerEngine::tickAutoAdvance() {
    if (isAudioLoaded() && !isAudioPaused() && hasSongEnded()) {
        return nextSong();
    }
    return {false, ""};
}

// Build a binary tree from the active playlist and flatten it with the chosen traversal
std::vector<Song*> PlayerEngine::shuffleActivePlaylist(const std::string& mode, bool autoPlay) {
    if (activeplaylist == -1 || myplaylist[activeplaylist].SongCount() == 0) {
        return {};
    }
    SongTree<Song> tree;
    myplaylist[activeplaylist].buildTree(tree);

    if (mode == "preorder") shuffledSongs = tree.preorder();
    else if (mode == "postorder") shuffledSongs = tree.postorder();
    else shuffledSongs = tree.inorder();

    if (!shuffledSongs.empty() && autoPlay) {
        shuffleMode = true;
        shuffleIndex = 0;
        startSong(shuffledSongs[0], recentlyPlayed);
        saveSongs(library, SONG_NUM);
    }
    return shuffledSongs;
}

std::vector<Song*> PlayerEngine::searchSongs(const std::string& query, const std::string& mode, bool recordHistory) {
    bool byArtist = (mode == "artist");
    std::vector<Song*> matches = searchtree.findMatches(query, byArtist);
    if (recordHistory && !query.empty() && !matches.empty()) {
        searchHistory.push(query);
    }
    return matches;
}

std::vector<Song> PlayerEngine::getSortedByPlays(bool mostToLeast) const {
    Song copy[SONG_NUM];
    for (int i = 0; i < SONG_NUM; i++) {
        copy[i] = library[i];
    }
    if (mostToLeast) {
        sortMostToLeast(copy, SONG_NUM);
    } else {
        sortLeastToMost(copy, SONG_NUM);
    }
    return std::vector<Song>(copy, copy + SONG_NUM);
}
