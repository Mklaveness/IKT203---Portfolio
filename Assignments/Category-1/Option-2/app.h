// option1.h : Option 2 (Advanced): Console Music Player.
#pragma once


#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"


#include "SongLibrary/TSongLibrary.h"
#include "TSong/TSong.h"
#include "UI/UI.h"
#include "SongPlayer/TSongPlayer.h"

int RunApp(int argc, char* argv[]);
static void BrowseLibrary(TSongLibrary& lib, TSongPlayer& player, int& position);
static void HistoryScreen(TSongPlayer& player);