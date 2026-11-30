//
// Created by mikae on 18.11.2026.
//

#ifndef MUSICPLAYER_UI_H
#define MUSICPLAYER_UI_H


#include<iomanip>

#include"../TSong/TSong.h"
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"




using namespace std;

void ShowNowPlaying(TSong* song);
void PrintMainMenu();
void BrowseLibrary(TLinkedList<TSong>& lib, TQueue<TSong>& wish, TQueue<TSong>& main, int libChoice);
void PrintSong(TSong* song);
void ClearScreen();
void HistoryScreen(TStack<TSong> &history);


void testData(TLinkedList<TSong>* list);


#endif //MUSICPLAYER_UI_H
