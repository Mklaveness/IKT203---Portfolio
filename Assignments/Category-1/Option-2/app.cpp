// Option 2 part of Assignments/Category-1
#include "app.h"

#include <iostream>
#include <conio.h> // library so that can use arrow keys to navigate the song library (fun!)

// Generiske datastrukturer (ligger i Common/DataStructures/)
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"

// Musikkspesifikk kode (ligger i Option-2/)
#include "SongLibrary/TSongLibrary.h"
#include "TSong/TSong.h"
#include "UI/UI.h"
#include "SongPlayer/TSongPlayer.h"



using namespace std;

int RunApp([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
    TSongLibrary songLibrary(10,true);
    songLibrary.LoadSongs();

    TQueue<TSong> mainQueue;
    TQueue<TSong> wishQueue;
    TSongPlayer songPlayer(wishQueue, mainQueue);
    TStack<TSong> historyStack;

    bool isRunning = true;
    int menuChoice = 0;
    int libChoice = 1;
    TSong* nowPlaying = nullptr;
    while (isRunning) {
        ShowNowPlaying(nowPlaying);
        PrintMainMenu();
        cin >> menuChoice;

        switch (menuChoice) {
            case 1: {
                BrowseLibrary(songLibrary.GetLibrary(), wishQueue, mainQueue, libChoice);
                break;
            }
            case 2: {
                nowPlaying = songPlayer.PlayNextSong(nowPlaying, historyStack);
                break;
            }
            case 3: {
                nowPlaying = songPlayer.PlayPreviousSong(historyStack);
                break;
            }
            case 4: HistoryScreen(historyStack); break;
            case 5: isRunning = false; break;
        }
    }
    return 0;
}