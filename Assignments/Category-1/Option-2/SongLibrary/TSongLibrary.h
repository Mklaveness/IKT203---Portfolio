//
// Created by mikae on 12.12.2026.
//

#ifndef IKT203_PORTFOLIO_TSONGLIBRARY_H
#define IKT203_PORTFOLIO_TSONGLIBRARY_H

#include "DataStructures/TLinkedList.hpp"
#include"../TSong/TSong.h"
#include"../Common//StructureReader.h"
#include <string>

class TSongLibrary {
private:
    TLinkedList<TSong> songLibrary;
    int songAmount;

    bool OnSongRead(const int aIndex, const int aTotalCount,
        const std::string& aArtist, const std::string& aTitle,
        const std::string& aYear, const std::string& aGenre,
        const std::string& aSource);

public:
    TSongLibrary(int songAmount, bool ownsData) : songAmount(songAmount), songLibrary(ownsData) {}
    ~TSongLibrary(){}

    void LoadSongs();
    TLinkedList<TSong>& GetLibrary();
};


#endif //IKT203_PORTFOLIO_TSONGLIBRARY_H
