// Option 2 part of Assignments/Category-1
#include "app.h"

#include <iostream>
#include <string>

#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"

#include "SongLibrary/TSongLibrary.h"
#include "SongPlayer/TSongPlayer.h"
#include "TSong/TSong.h"
#include "UI/UI.h"


static void BrowseLibrary(TSongLibrary& lib, TSongPlayer& player) {
    std::string message;
    bool browsing = true;
    int nav = 0;

    while (browsing) {
        PrintBrowseScreen(lib.Current(), message);
        message.clear();
        std::cin >> nav;
        switch (nav) {
            case 1: {
                if (!lib.MovePrev()) message = "Go back not possible(you are at the start of the library)";
                break;
            }
            case 2: {
                if (!lib.MoveNext()) message = "Not possible no more songs in library";
                break;
            }
            case 3: {
                player.AddToWish(lib.Current());
                message = "Song added to wish queue";
                break;
            }
            case 4: {
                player.AddToMain(lib.Current());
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
    TSong* nowPlaying = nullptr;
    std::string message;

    while (isRunning) {
        ShowNowPlaying(nowPlaying);
        PrintMessage(message);
        message.clear();
        PrintMainMenu();
        std::cin >> menuChoice;


        switch (menuChoice) {
            case 1: {
                if (songLibrary.Current() == nullptr) message = "The lib is empty";
                else BrowseLibrary(songLibrary, songPlayer);
                break;
            }
            case 2: {
                TSong* next = songPlayer.PlayNextSong(nowPlaying);
                if (next != nullptr) nowPlaying = next;
                else message = "No songs in queue";
                break;
                break;
            }
            case 3: {
                TSong* prev = songPlayer.PlayPreviousSong();
                if (prev != nullptr) nowPlaying = prev;
                else message = "No songs in history";
                break;
            }
            case 4: HistoryScreen(songPlayer); break;
            case 5: isRunning = false; break;
            default: message = "invalid choice"; break;
        }
    }
    return 0;
}


