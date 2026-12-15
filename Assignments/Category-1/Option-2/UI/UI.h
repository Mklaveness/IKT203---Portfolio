#ifndef MUSICPLAYER_UI_H
#define MUSICPLAYER_UI_H

#include<string>

#include"../TSong/TSong.h"
#include "DataStructures/TStack.hpp"



void ClearScreen();
void PrintSong(TSong* song);
void ShowNowPlaying(TSong* song);
void PrintMainMenu();
void PrintMessage(const std::string& message);
void PrintBrowseScreen(TSong* song, const std::string& message);
void PrintHistoryScreen(TStack<TSong>& history);

#endif //MUSICPLAYER_UI_H
