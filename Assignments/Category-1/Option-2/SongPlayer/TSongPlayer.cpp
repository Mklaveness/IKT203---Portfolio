//
// Created by mikae on 18.11.2026.
//

#include "TSongPlayer.h"


TSongPlayer::TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue) : wishQueue(wishQueue), mainQueue(mainQueue){}


ESongStatus TSongPlayer::PlaySong(TSong* song) {
    if (song == nullptr) {
        ShowNowPlaying(song);
        return Stopped;
    }
    int totalSec = (song->GetMinutes()*60) + song->GetSeconds();
    int elapsed = 0;
    int ticks = 0;
    bool paused = false;

    ShowNowPlaying(song);

    while (elapsed < totalSec) {

        PrintProgressBar(elapsed, totalSec);
        if (paused) cout << " Paused" << flush;

        if (_kbhit()) {
            int key = _getch();
            switch (key) {
                case 'p': paused = !paused;
                    ShowNowPlaying(song);   // tegn på nytt så "PAUSED" forsvinner
                    break;
                case 'n': return Skipped;
                case 's': return Stopped;
            }
        }

        Sleep(100);
        if (!paused && ++ticks == 10) {   // 10 × 100 ms = 1 sekund
            ticks = 0;
            elapsed++;
        }
    }
    PrintProgressBar(totalSec, totalSec);
    return Finished;
}


TSong* TSongPlayer::PlayNextSong() {
    if (wishQueue.IsEmpty() && mainQueue.IsEmpty()) {
        return nullptr;
    }
    if (wishQueue.IsEmpty()) {
        TSong* song = mainQueue.Peek();
        mainQueue.Dequeue();
        return song;
    }
    else {
        TSong* song = wishQueue.Peek();
        wishQueue.Dequeue();
        return song;
    }
}

TSong* TSongPlayer::PlayPreviousSong(TStack<TSong> &history) {
    if (history.IsEmpty()) {
        cout << "no songs to play in history" << "\n";
        return nullptr;
    }

    TSong* prev = history.Peek();
    history.Pop();

    return prev;
}