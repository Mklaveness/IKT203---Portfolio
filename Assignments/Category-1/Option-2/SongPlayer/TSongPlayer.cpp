//
// Created by mikae on 18.11.2026.
//

#include "TSongPlayer.h"


TSongPlayer::TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue, TStack<TSong>& history) : wishQueue(wishQueue), mainQueue(mainQueue), history(history){}


TSong* TSongPlayer::PlayNextSong(TSong* current) {
    if (current != nullptr) {
        history.Push(current);
    }

    if (wishQueue.IsEmpty() && mainQueue.IsEmpty()) {
        return nullptr;
    }

    TSong* song;
    if (wishQueue.IsEmpty()) {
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

TSong* TSongPlayer::PlayPreviousSong() {
    if (history.IsEmpty()) {
        std::cout << "no songs to play in history" << "\n";
        return nullptr;
    }

    TSong* prev = history.Peek();
    history.Pop();

    return prev;
}

void TSongPlayer::AddToWish(TSong* song) {
    if (song != nullptr) {
        wishQueue.Enqueue(song);
    }
}

void TSongPlayer::AddToMain(TSong* song) {
    if (song != nullptr) {
        mainQueue.Enqueue(song);
    }
}

TStack<TSong>& TSongPlayer::GetHistory() {
    return history;
}

