#ifndef IKT203_PORTFOLIO_TTOKENIZER_H
#define IKT203_PORTFOLIO_TTOKENIZER_H
#include <iostream>
#include <string>
#include <cctype>
#include "TToken.h"


class TTokenizer {
    TToken* tokenArray[256] = {};
    int tokenCounter = 0;


    bool AddToken(TToken* token);

    void ClearArray();

public:
    TTokenizer() = default;
    ~TTokenizer() {
        ClearArray();
    }

    TTokenizer(const TTokenizer&) = delete;
    TTokenizer& operator=(const TTokenizer&) = delete;

    //Time O(n)
    //Space O(n)
    bool Tokenize(const std::string &expression);

    //Getters

    TToken* GetToken(int index) const;

    int GetTokenCount() const;
};


#endif //IKT203_PORTFOLIO_TTOKENIZER_H
