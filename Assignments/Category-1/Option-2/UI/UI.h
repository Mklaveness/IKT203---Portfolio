//
// Created by mikae on 18.11.2026.
//

#ifndef MUSICPLAYER_UI_H
#define MUSICPLAYER_UI_H

#include<conio.h>
#include<iomanip>

#include"../TSong/TSong.h"
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"




using namespace std;

void ShowNowPlaying(TSong* song);
void PrintMainMenu();
void BrowseLibrary(TLinkedList<TSong>& lib, TQueue<TSong>& wish, TQueue<TSong>& main, int libChoice);
void PrintSong(TSong* song);
void ClearScreen();
void PrintProgressBar(int elapsed, int total);
void PrintTime(int seconds);

void testData(TLinkedList<TSong>* list);


#endif //MUSICPLAYER_UI_H
