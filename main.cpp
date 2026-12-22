#include <iostream>
#include <string>
#include <objbase.h>
#include "PlayerEngine.h"
#include "GuiApp.h"
#include "Menu.h"

using namespace std;

static void runConsoleApp(PlayerEngine& engine) {
    string username;
    cout << "=================== MP3 PLAYER ===================" << endl;
    do {
        cout << "Enter your username: ";
        getline(cin, username);
        if (!PlayerEngine::isUsernameValid(username)) {
            cout << "Use only letters, numbers, or underscores." << endl;
        }
    } while (!PlayerEngine::isUsernameValid(username));
    cout << endl;
    cout << engine.login(username).message << endl;

    int choice;
    cout << endl;
    do {
        cout << "1. Playlist Options" << endl;
        cout << "2. Song Options" << endl;
        cout << "3. Search Options" << endl;
        cout << "4. Library Options" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        choice = Validate();

        switch (choice) {
            case 1:
                playlistOptions(engine.myplaylist, engine.activeplaylist, engine.playlistCount, engine.library, PlayerEngine::SONG_NUM);
                break;
            case 2:
                songOptions(engine.myplaylist, engine.activeplaylist, engine.recentlyPlayed, engine.library, PlayerEngine::SONG_NUM);
                break;
            case 3:
                searchOptions(engine.searchtree, engine.searchHistory);
                break;
            case 4:
                libraryOptions(engine.library, PlayerEngine::SONG_NUM);
                break;
            case 0:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    // Save playlists and updated play counts on exit
    engine.saveAll();
}

int main(int argc, char* argv[]) {
    // WebView2 requires STA (COINIT_APARTMENTTHREADED); initialize it before miniaudio's COM init.
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    // Initialize library and audio engine, then launch either GUI or Console mode
    PlayerEngine engine;
    if (!engine.songsLoaded) {
        cout << "Failed to load Songs.txt. Make sure the file exists next to the program." << endl;
        return 1;
    }

    if (argc > 1 && string(argv[1]) == "--console") {
        runConsoleApp(engine);
        return 0;
    }
    if (argc > 1 && string(argv[1]) == "--gui") {
        return runGuiApp(engine);
    }

    cout << "1. Launch GUI (WebView)\n2. Console Mode\nChoose mode: ";
    int mode = Validate();
    if (mode == 2) {
        cin.ignore(10000, '\n');
        runConsoleApp(engine);
        return 0;
    }
    return runGuiApp(engine);
}
