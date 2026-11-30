//
// Created by mikae on 10.11.2026.
//

#include "TSong.h"


TSong::TSong(const string& name, const string& artist, const string& album, int minutes, int seconds) : name(name), artist(artist), album(album), minutes(minutes), seconds(seconds){}
TSong::~TSong(){}




string TSong::GetName() {
    return name;
}
string TSong::GetArtist() {
    return artist;
}
string TSong::GetAlbum() {
    return album;
}
int TSong::GetMinutes() {
    return minutes;
}

int TSong::GetSeconds() {
    return seconds;
}



ostream& operator<<(ostream& os, const TSong& Song)
{
    os << "Song: " << Song.name << " - " << "Artist: " << Song.artist << "\n";
    return os;
}
