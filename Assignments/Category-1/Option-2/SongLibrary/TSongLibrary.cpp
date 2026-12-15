//
// Created by mikae on 12.12.2026.
//

#include "TSongLibrary.h"


//time O(1) every append O(1)
//space O(n)
void TSongLibrary::LoadSongs()
{
    ReadSongsFromFile(this, &TSongLibrary::OnSongRead);
    TNode<TSong>* first = songLibrary.GetHead()->GetNext();
    cursor = (first != songLibrary.GetTail()) ? first : nullptr;
}

bool TSongLibrary::OnSongRead(const int aIndex, [[maybe_unused]] const int aTotalCount,
                              const std::string& aArtist, const std::string& aTitle,
                              const std::string& aYear, const std::string& aGenre,
                              const std::string& aSource) {
    if (aIndex == aTotalCount) {
        return false;
    }
    std::string source = aSource;
    if (!source.empty() && source.back() == '\r') source.pop_back();

    auto* song = new TSong(aArtist, aTitle, aYear, aGenre, source);
    songLibrary.Append(song);

    return true;
}

TSong* TSongLibrary::Current() {
    return cursor != nullptr ? cursor->GetData() : nullptr;
}

//time: O(1) next pointer directly from stored cursor. previous solution idx, and would be O(n) because of traversal
bool TSongLibrary::MoveNext() {
    if (cursor == nullptr || cursor->GetNext() == songLibrary.GetTail()) {
        return false;
    }
    cursor = cursor->GetNext();
    return true;
}

//time: O(1) prev pointer directly from stored cursor. previous solution idx, and would be O(n) because of traversal
bool TSongLibrary::MovePrev() {
    if (cursor == nullptr || cursor->GetPrev() == songLibrary.GetHead()) {
        return false;
    }
    cursor = cursor->GetPrev();
    return true;
}