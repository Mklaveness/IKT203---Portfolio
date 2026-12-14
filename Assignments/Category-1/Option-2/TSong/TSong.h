//
// Created by mikae on 10.11.2026.
//

#ifndef MUSICPLAYER_TSONG_H
#define MUSICPLAYER_TSONG_H
#include<iostream>
#include<ctime>

#include<ostream>


class TSong {
private:
    std::string artist;
    std::string title;
    std::string year;
    std::string genre;
    std::string source;



public:
    TSong(const std::string& artist, const std::string& title, const std::string& year, const std::string& genre, const std::string& source);

    std::string GetName();
    std::string GetArtist();


    friend std::ostream& operator<<(std::ostream& os, const TSong& song);
};



#endif //MUSICPLAYER_TSONG_H
