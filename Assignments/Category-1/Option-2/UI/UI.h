#ifndef MUSICPLAYER_UI_H
#define MUSICPLAYER_UI_H

constexpr int INPUT_ENDED = -1;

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
int ReadChoice();

#endif //MUSICPLAYER_UI_H
