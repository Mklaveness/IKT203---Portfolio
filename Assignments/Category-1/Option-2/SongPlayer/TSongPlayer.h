//
// Created by mikae on 18.11.2026.
//

#ifndef MUSICPLAYER_TSONGPLAYER_H
#define MUSICPLAYER_TSONGPLAYER_H

#include"../TSong/TSong.h"
#include"../UI/UI.h"



class TSongPlayer {
private:
    TQueue<TSong>& wishQueue;
    TQueue<TSong>& mainQueue;
    TStack<TSong>& history;

public:
    TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue, TStack<TSong>& history);
    ~TSongPlayer() = default;

    void AddToWish(TSong* song);
    void AddToMain(TSong* song);
    TSong* PlayNextSong(TSong* current);
    TSong* PlayPreviousSong();
    TStack<TSong>& GetHistory();
};


#endif //MUSICPLAYER_TSONGPLAYER_H
