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



ostream& operator<<(ostream& os, const TSong& TSong)
{
    os << "Song: " << TSong.name << " - " << "Artist: " << TSong.artist << "\n";
    return os;
}
