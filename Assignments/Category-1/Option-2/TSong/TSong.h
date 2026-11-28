//
// Created by mikae on 10.11.2026.
//

#ifndef MUSICPLAYER_TSONG_H
#define MUSICPLAYER_TSONG_H
#include<iostream>
#include<ctime>

#include<ostream>

using namespace std;

class TSong {
private:
    string name;
    string artist;
    string album;
    int minutes;
    int seconds;


public:
    TSong(const string& Name, const string& artist, const string& album, int minutes, int seconds);
    ~TSong();

    string GetName();
    string GetArtist();
    string GetAlbum();
    int GetMinutes();
    int GetSeconds();


    friend ostream& operator<<(ostream& os, const TSong& song);
};



#endif //MUSICPLAYER_TSONG_H
