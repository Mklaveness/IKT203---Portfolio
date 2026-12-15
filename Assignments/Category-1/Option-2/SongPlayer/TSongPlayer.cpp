#include "TSongPlayer.h"

//every function O(1) | push, dequeue, pop, enqueue

TSongPlayer::TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue, TStack<TSong>& history) : wishQueue(wishQueue), mainQueue(mainQueue), history(history){}


TSong* TSongPlayer::PlayNextSong(TSong* current) {
    if (wishQueue.IsEmpty() && mainQueue.IsEmpty()) {
        return nullptr;
    }

    if (current != nullptr) {
        history.Push(current);
    }

    if (wishQueue.IsEmpty()) {
        return mainQueue.Dequeue();
    }

    return wishQueue.Dequeue();
}

TSong* TSongPlayer::PlayPreviousSong() {
    if (history.IsEmpty()) return nullptr;

    TSong* prev = history.Pop();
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

