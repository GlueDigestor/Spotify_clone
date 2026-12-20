#ifndef PLAYER_ENGINE_H_INCLUDED
#define PLAYER_ENGINE_H_INCLUDED

#include <string>
#include <vector>
#include "Song.h"
#include "Playlist.h"
#include "SongTree.h"
#include "SongBST.h"
#include "SongStack.h"

struct ActionResult {
    bool ok;
    std::string message;
};

// Shared engine holding all C++ data structures, file persistence, and miniaudio state.
// Both Console Mode and the WebView2 GUI run against this single class.
class PlayerEngine {
public:
    static constexpr int SONG_NUM = 14;
    static constexpr int MAX_PLAYLISTS = 10;

    Song library[SONG_NUM];
    Playlist<Song> myplaylist[MAX_PLAYLISTS];
    int playlistCount = 0;
    int activeplaylist = -1;
    Playlist<Song> favorites;
    SongBST<Song> searchtree;
    SongStack<Song> searchHistory;
    SongStack<Song> recentlyPlayed;
    std::string username;
    bool songsLoaded = false;

    std::vector<Song*> shuffledSongs;
    int shuffleIndex = -1;
    bool shuffleMode = false;

    PlayerEngine();
    ~PlayerEngine();

    // User & persistence
    ActionResult login(const std::string& name);
    void saveAll();

    // Playlist operations
    ActionResult createPlaylist(const std::string& name, bool addAll = false);
    ActionResult selectPlaylist(int index);
    ActionResult renamePlaylist(int index, const std::string& newName);
    ActionResult deletePlaylist(int index);
    ActionResult addSongToPlaylist(int id, int position = -1);
    ActionResult deleteSongFromPlaylist(int id);
    ActionResult removeDuplicates();
    double getActivePlaylistDuration();

    // Favorites
    ActionResult addFavorite(int id);
    ActionResult removeFavorite(int id);

    // Playback & shuffle
    ActionResult playSongById(int id);
    ActionResult playActivePlaylist();
    ActionResult nextSong();
    ActionResult prevSong();
    ActionResult togglePause();
    ActionResult tickAutoAdvance();
    std::vector<Song*> shuffleActivePlaylist(const std::string& mode, bool autoPlay = true);

    // Search & sort
    std::vector<Song*> searchSongs(const std::string& query, const std::string& mode, bool recordHistory = true);
    std::vector<Song> getSortedByPlays(bool mostToLeast) const;
};

#endif // PLAYER_ENGINE_H_INCLUDED
