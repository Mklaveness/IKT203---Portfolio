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

public:
    TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue);
    ~TSongPlayer() = default;

    
    TSong* PlayNextSong(TSong* current, TStack<TSong> &history);
    TSong* PlayPreviousSong(TStack<TSong> &history);
};


#endif //MUSICPLAYER_TSONGPLAYER_H
