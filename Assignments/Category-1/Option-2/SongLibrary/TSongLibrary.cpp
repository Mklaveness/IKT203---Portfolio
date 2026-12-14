//
// Created by mikae on 12.12.2026.
//

#include "TSongLibrary.h"


void TSongLibrary::LoadSongs()
{
    ReadSongsFromFile(this, &TSongLibrary::OnSongRead);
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

TLinkedList<TSong>& TSongLibrary::GetLibrary() {
    return songLibrary;
}

TSong* TSongLibrary::GetSong(int idx) {
    return songLibrary.GetObject(idx);
}

int TSongLibrary::GetCount() {
    return songLibrary.GetCount();
}

bool TSongLibrary::IsValidIndex(int i) {
    if (i >= 0 && i < songLibrary.GetCount()) {
        return true;
    }
    return false;
}