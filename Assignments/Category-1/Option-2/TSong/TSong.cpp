//
// Created by mikae on 10.11.2026.
//

#include "TSong.h"


TSong::TSong(const std::string& artist, const std::string& title, const std::string& year, const std::string& genre, const std::string& source) :
title(title), artist(artist), year(year), genre(genre), source(source){}


std::string TSong::GetName() {
    return title;
}
std::string TSong::GetArtist() {
    return artist;
}


std::ostream& operator<<(std::ostream& os, const TSong& Song)
{
    os << "Song: " << Song.title << " - " << "Artist: " << Song.artist << "\n";
    return os;
}
