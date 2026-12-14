// Option 2 part of Assignments/Category-1
#include "app.h"
#include <iostream>





static void BrowseLibrary(TSongLibrary& lib, TSongPlayer& player, int& position) {
    std::string message;
    bool browsing = true;
    int nav = 0;

    while (browsing) {
        PrintBrowseScreen(lib.GetSong(position), message);
        message.clear();
        std::cin >> nav;
        switch (nav) {
            case 1: {
                if (lib.IsValidIndex(position - 1)) position--;
                else message = "Go back not possible(you are at the start of the library)";
                break;
            }
            case 2: {
                if (lib.IsValidIndex(position + 1)) position++;
                else message = "Not possible no more songs in library";
                break;
            }
            case 3: {
                player.AddToWish(lib.GetSong(position));
                message = "Song added to wish queue";
                break;
            }
            case 4: {
                player.AddToMain(lib.GetSong(position));
                message = "Song added to main queue";
                break;
            }
            case 5: {
                browsing = false;
                break;
            }
            default: message = "invalid choice"; break;
        }
    }
}

static void HistoryScreen(TSongPlayer& player) {
    bool showing = true;
    while (showing) {
        PrintHistoryScreen(player.GetHistory());
        int option;
        std::cin >> option;
        switch (option) {
            case 1: showing = false; break;
        }
    }
}

int RunApp([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
    TSongLibrary songLibrary;
    songLibrary.LoadSongs();

    TQueue<TSong> mainQueue;
    TQueue<TSong> wishQueue;
    TStack<TSong> historyStack;
    TSongPlayer songPlayer(wishQueue, mainQueue, historyStack);

    bool isRunning = true;
    int menuChoice = 0;
    int libChoice = 0;
    TSong* nowPlaying = nullptr;
    while (isRunning) {
        ShowNowPlaying(nowPlaying);
        PrintMainMenu();
        std::cin >> menuChoice;


        switch (menuChoice) {
            case 1: {
                BrowseLibrary(songLibrary, songPlayer, libChoice);
                break;
            }
            case 2: {
                nowPlaying = songPlayer.PlayNextSong(nowPlaying);
                break;
            }
            case 3: {
                nowPlaying = songPlayer.PlayPreviousSong();
                break;
            }
            case 4: HistoryScreen(songPlayer); break;
            case 5: isRunning = false; break;
        }
    }
    return 0;
}


