//
// Created by mikae on 18.11.2026.
//

#include "TSongPlayer.h"


TSongPlayer::TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue) : wishQueue(wishQueue), mainQueue(mainQueue){}


TSong* TSongPlayer::PlayNextSong(TSong* current, TStack<TSong> &history) {
    if (current != nullptr) {
        history.Push(current);
    }

    if (wishQueue.IsEmpty() && mainQueue.IsEmpty()) {
        cout << "wish queue runned empty" << endl;
        return nullptr;
    }


    TSong* song;
    if (wishQueue.IsEmpty()) {
        cout << "this line is runned" << endl;
        song = mainQueue.Peek();
        mainQueue.Dequeue();
        return song;
    }
    else {
        song = wishQueue.Peek();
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

