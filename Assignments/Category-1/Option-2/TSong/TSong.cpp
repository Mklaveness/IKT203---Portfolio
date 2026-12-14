//
// Created by mikae on 10.11.2026.
//

#include "TSong.h"


TSong::TSong(const string& artist, const string& title, const string& year, const string& genre, const string& source) :
title(title), artist(artist), year(year), genre(genre), source(source){}
TSong::~TSong(){}




string TSong::GetName() {
    return title;
}
string TSong::GetArtist() {
    return artist;
}




ostream& operator<<(ostream& os, const TSong& Song)
{
    os << "Song: " << Song.title << " - " << "Artist: " << Song.artist << "\n";
    return os;
}
