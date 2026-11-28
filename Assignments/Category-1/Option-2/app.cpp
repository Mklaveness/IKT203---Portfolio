// Option 2 part of Assignments/Category-1
#include "app.h"

#include <iostream>
#include <conio.h> // library so that can use arrow keys to navigate the song library (fun!)

// Generiske datastrukturer (ligger i Common/DataStructures/)
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"

// Musikkspesifikk kode (ligger i Option-2/)
#include "TSong/TSong.h"
#include "UI/UI.h"
#include "SongPlayer/TSongPlayer.h"

using namespace std;

int RunApp([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
    TLinkedList<TSong> songLibrary(false);
    TQueue<TSong> mainQueue;
    TQueue<TSong> wishQueue;
    testData(&songLibrary);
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
                BrowseLibrary(songLibrary, wishQueue, mainQueue, libChoice);
                break;
            }
            case 2: {
                if (nowPlaying == nullptr) nowPlaying = songPlayer.PlayNextSong();
                while (nowPlaying != nullptr) {
                    ESongStatus result = songPlayer.PlaySong(nowPlaying);
                    if (result == ESongStatus::Stopped) break;

                    historyStack.Push(nowPlaying);
                    nowPlaying = songPlayer.PlayNextSong();
                }
                break;
            }
            case 3: {
                if (nowPlaying != nullptr) {
                    historyStack.Push(nowPlaying);
                }
                nowPlaying = songPlayer.PlayNextSong();
                break;
            }
            case 4: nowPlaying = songPlayer.PlayPreviousSong(historyStack); break;
            case 5: historyStack.ShowHistory(); break;
            case 7: isRunning = false; break;
        }
    }
    return 0;
}