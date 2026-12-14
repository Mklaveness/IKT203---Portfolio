#pragma once
#include <functional>
#include <string>
#include <cctype>
template <typename T>
using FCompareFunction = std::function<bool(const T* a, const T* b)>;

inline int FCompareStrings(const std::string& a, const std::string& b)
{
    //Gets the length of the shortest name.
    size_t size = (a.length() < b.length()) ? a.length() : b.length();

    for (size_t i = 0; i < size; i++) {
        int aLetter = std::tolower(static_cast<unsigned char>(a[i]));
        int bLetter = std::tolower(static_cast<unsigned char>(b[i]));

        if (aLetter != bLetter) {
            return (aLetter < bLetter) ? -1 : 1; //If a letter comes before b letter, then send -1 else 1
        }
    }
    //All the letters are the same at this point. Shortest name comes first or continue.
    if (a.length() == b.length()) { return 0; }
    else return (a.length() < b.length()) ? -1 : 1;
}