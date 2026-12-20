#include <windows.h>
#include "webview/webview.h"
#include "GuiApp.h"
#include "JsonUtil.h"

#include <functional>
#include <sstream>
#include <string>
#include <unordered_map>

namespace {

std::string getExecutableDir() {
    char buffer[MAX_PATH];
    DWORD len = GetModuleFileNameA(nullptr, buffer, MAX_PATH);
    std::string path(buffer, len);
    size_t slash = path.find_last_of("\\/");
    return (slash == std::string::npos) ? "." : path.substr(0, slash);
}

std::string buildPlaylistsJson(PlayerEngine& engine) {
    std::ostringstream os;
    os << "[";
    for (int i = 0; i < engine.playlistCount; i++) {
        if (i > 0) os << ",";
        os << "{\"index\":" << i
           << ",\"name\":" << json::str(engine.myplaylist[i].getPlaylistName())
           << ",\"count\":" << engine.myplaylist[i].SongCount() << "}";
    }
    os << "]";
    return os.str();
}

std::string buildStateJson(PlayerEngine& engine) {
    std::vector<Song*> libPtrs;
    libPtrs.reserve(PlayerEngine::SONG_NUM);
    for (int i = 0; i < PlayerEngine::SONG_NUM; i++) {
        libPtrs.push_back(&engine.library[i]);
    }

    std::vector<Song*> activeSongs;
    std::string activeName;
    if (engine.activeplaylist >= 0 && engine.activeplaylist < engine.playlistCount) {
        activeName = engine.myplaylist[engine.activeplaylist].getPlaylistName();
        activeSongs = engine.myplaylist[engine.activeplaylist].getSongs();
    }

    StackNode<Song>* lastNode = engine.recentlyPlayed.peek();
    Song* lastSong = (lastNode && lastNode->song) ? lastNode->song : nullptr;

    float cursorSec = 0.0f;
    float lengthSec = 0.0f;
    getAudioTimes(cursorSec, lengthSec);

    std::ostringstream os;
    os << "{"
       << "\"username\":" << json::str(engine.username) << ","
       << "\"songsLoaded\":" << (engine.songsLoaded ? "true" : "false") << ","
       << "\"playlists\":" << buildPlaylistsJson(engine) << ","
       << "\"activePlaylistIndex\":" << engine.activeplaylist << ","
       << "\"activePlaylistName\":" << json::str(activeName) << ","
       << "\"shuffleMode\":" << (engine.shuffleMode ? "true" : "false") << ","
       << "\"library\":" << json::songList(libPtrs) << ","
       << "\"playlist\":" << json::songList(activeSongs) << ","
       << "\"favorites\":" << json::songList(engine.favorites.getSongs()) << ","
       << "\"recentlyPlayed\":" << json::songList(engine.recentlyPlayed.toSongVector()) << ","
       << "\"searchHistory\":" << json::stringList(engine.searchHistory.toStringVector()) << ","
       << "\"lastPlayed\":" << (lastSong ? json::song(*lastSong) : "null") << ","
       << "\"audio\":{"
           << "\"loaded\":" << (isAudioLoaded() ? "true" : "false") << ","
           << "\"paused\":" << (isAudioPaused() ? "true" : "false") << ","
           << "\"cursorSec\":" << static_cast<int>(cursorSec) << ","
           << "\"lengthSec\":" << static_cast<int>(lengthSec)
       << "}"
       << "}";
    return os.str();
}

std::string makeResponse(bool ok, const std::string& message, const std::string& dataJson, PlayerEngine& engine) {
    std::ostringstream os;
    os << "{"
       << "\"ok\":" << (ok ? "true" : "false") << ","
       << "\"message\":" << json::str(message) << ","
       << "\"data\":" << (dataJson.empty() ? "null" : dataJson) << ","
       << "\"state\":" << buildStateJson(engine)
       << "}";
    return os.str();
}

using CommandHandler = std::function<std::string(const std::string& req)>;

} // namespace

int runGuiApp(PlayerEngine& engine) {
    webview::webview w(false, nullptr);
    w.set_title("Cooked by EUI");
    w.set_size(1160, 740, WEBVIEW_HINT_NONE);

    std::unordered_map<std::string, CommandHandler> handlers = {
        {"getState", [&](const std::string&) {
            return makeResponse(true, "", "null", engine);
        }},
        {"tick", [&](const std::string&) {
            ActionResult res = engine.tickAutoAdvance();
            return makeResponse(true, res.message, "null", engine);
        }},
        {"login", [&](const std::string& req) {
            ActionResult res = engine.login(json::argString(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"createPlaylist", [&](const std::string& req) {
            bool addAll = (json::argString(req, 2) == "1" || json::argString(req, 2) == "true");
            ActionResult res = engine.createPlaylist(json::argString(req, 1), addAll);
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"selectPlaylist", [&](const std::string& req) {
            ActionResult res = engine.selectPlaylist(json::argInt(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"renamePlaylist", [&](const std::string& req) {
            ActionResult res = engine.renamePlaylist(json::argInt(req, 1), json::argString(req, 2));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"deletePlaylist", [&](const std::string& req) {
            ActionResult res = engine.deletePlaylist(json::argInt(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"addSong", [&](const std::string& req) {
            int pos = json::argInt(req, 2, -1);
            ActionResult res = engine.addSongToPlaylist(json::argInt(req, 1), pos);
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"deleteSong", [&](const std::string& req) {
            ActionResult res = engine.deleteSongFromPlaylist(json::argInt(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"removeDuplicates", [&](const std::string&) {
            ActionResult res = engine.removeDuplicates();
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"getDuration", [&](const std::string&) {
            double total = engine.getActivePlaylistDuration();
            std::ostringstream os;
            os << static_cast<int>(total);
            return makeResponse(true, "", os.str(), engine);
        }},
        {"addFavorite", [&](const std::string& req) {
            ActionResult res = engine.addFavorite(json::argInt(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"removeFavorite", [&](const std::string& req) {
            ActionResult res = engine.removeFavorite(json::argInt(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"playSong", [&](const std::string& req) {
            ActionResult res = engine.playSongById(json::argInt(req, 1));
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"playPlaylist", [&](const std::string&) {
            ActionResult res = engine.playActivePlaylist();
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"nextSong", [&](const std::string&) {
            ActionResult res = engine.nextSong();
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"prevSong", [&](const std::string&) {
            ActionResult res = engine.prevSong();
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"togglePause", [&](const std::string&) {
            ActionResult res = engine.togglePause();
            return makeResponse(res.ok, res.message, "null", engine);
        }},
        {"setVolume", [&](const std::string& req) {
            int pct = json::argInt(req, 1, 80);
            if (pct < 0) pct = 0;
            if (pct > 100) pct = 100;
            setAudioVolume(static_cast<float>(pct) / 100.0f);
            return makeResponse(true, "", "null", engine);
        }},
        {"shuffle", [&](const std::string& req) {
            if (engine.activeplaylist == -1) {
                return makeResponse(false, "Please select a playlist first", "[]", engine);
            }
            if (engine.myplaylist[engine.activeplaylist].SongCount() == 0) {
                return makeResponse(false, "Your playlist is empty", "[]", engine);
            }
            std::string mode = json::argString(req, 1);
            auto songs = engine.shuffleActivePlaylist(mode, true);
            return makeResponse(true, "Shuffled (" + mode + ")", json::songList(songs), engine);
        }},
        {"search", [&](const std::string& req) {
            std::string query = json::argString(req, 1);
            std::string mode = json::argString(req, 2);
            bool record = (json::argString(req, 3) != "0");
            auto matches = engine.searchSongs(query, mode, record);
            std::string msg = (matches.empty() && !query.empty()) ? "No matching songs found" : "";
            return makeResponse(true, msg, json::songList(matches), engine);
        }},
        {"sortPlays", [&](const std::string& req) {
            bool mostToLeast = (json::argString(req, 1) != "asc");
            auto sorted = engine.getSortedByPlays(mostToLeast);
            return makeResponse(true, "", json::songValueList(sorted), engine);
        }}
    };

    w.bind("cppDispatch", [&](const std::string& req) -> std::string {
        std::string action = json::argString(req, 0);
        auto it = handlers.find(action);
        if (it == handlers.end()) {
            return makeResponse(false, "Unknown action: " + action, "null", engine);
        }
        return it->second(req);
    });

    std::string uiPath = getExecutableDir() + "\\web\\index.html";
    for (char& c : uiPath) {
        if (c == '\\') c = '/';
    }
    w.navigate("file:///" + uiPath);
    w.run();
    return 0;
}
