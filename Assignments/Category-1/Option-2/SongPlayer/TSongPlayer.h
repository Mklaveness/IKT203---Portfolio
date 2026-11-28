//
// Created by mikae on 18.11.2026.
//

#ifndef MUSICPLAYER_TSONGPLAYER_H
#define MUSICPLAYER_TSONGPLAYER_H
#include"../TSong/TSong.h"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"

#include"../UI/UI.h"

#include<chrono>
#define WIN32_LEAN_AND_MEAN   // hopper over delene av Windows som definerer byte
#define NOMINMAX              // unngår at min/max blir makroer
#include <windows.h>

enum ESongStatus {
    Unplayed,
    Finished,
    Skipped,
    Paused,
    Stopped
};

class TSongPlayer {
private:
    TQueue<TSong>& wishQueue;
    TQueue<TSong>& mainQueue;

public:
    TSongPlayer(TQueue<TSong>& wishQueue, TQueue<TSong>& mainQueue);
    ~TSongPlayer() = default;

    TSong* PlayNextSong();
    TSong* PlayPreviousSong(TStack<TSong> &history);
    ESongStatus PlaySong(TSong* song);
};


#endif //MUSICPLAYER_TSONGPLAYER_H
