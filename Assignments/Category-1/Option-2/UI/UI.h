//
// Created by mikae on 18.11.2026.
//

#ifndef MUSICPLAYER_UI_H
#define MUSICPLAYER_UI_H

#include"../TSong/TSong.h"
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"



void ClearScreen();
void PrintSong(TSong* song);
void ShowNowPlaying(TSong* song);
void PrintMainMenu();
void PrintMessage(const std::string& message);
void PrintBrowseScreen(TSong* song, const std::string& message);
void PrintHistoryScreen(TStack<TSong>& history);

#endif //MUSICPLAYER_UI_H
