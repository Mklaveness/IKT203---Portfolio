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
    string artist;
    string title;
    string year;
    string genre;
    string source;



public:
    TSong(const string& artist, const string& title, const string& year, const string& genre, const string& source);
    ~TSong();

    string GetName();
    string GetArtist();


    friend ostream& operator<<(ostream& os, const TSong& song);
};



#endif //MUSICPLAYER_TSONG_H
