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
    TLinkedList<TSong> songLibrary {true};

    //cursor to store access to direct node O(1) instead of traversing the list O(n)
    TNode<TSong>* cursor = nullptr;

    bool OnSongRead(int aIndex, int aTotalCount,
        const std::string& aArtist, const std::string& aTitle,
        const std::string& aYear, const std::string& aGenre,
        const std::string& aSource);

public:
    TSongLibrary() = default;

    void LoadSongs();

    TSong* Current();
    bool MoveNext();
    bool MovePrev();
};


#endif //IKT203_PORTFOLIO_TSONGLIBRARY_H
