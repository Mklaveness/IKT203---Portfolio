//
// Created by Sander on 12/8/2026.
//

#ifndef IKT203_PORTFOLIO_TTOKENIZER_H
#define IKT203_PORTFOLIO_TTOKENIZER_H
#include <iostream>
#include <string>
#include <cctype>
#include <utility>


enum class TTokenType {
    NUMBER,
    VARIABLE,
    OPERATOR,
    FUNCTION,
    LEFT_BRACKET,
    RIGHT_BRACKET,
};


class TToken {
    std::string _value;
    TTokenType _type;

    public:

    TToken(const TTokenType type, std::string value) : _value(std::move(value)), _type(type) {}

    void SetValue(const std::string &value) {
        _value = value;
    }

    std::string GetValue() const {
        return _value;
    }
    TTokenType GetType() const {
        return _type;
    }
};

class Tokenizer {
    TToken* _tokenArray[256] = {};
    int _tokenCounter = 0;



    bool AddToken(TToken* token) {
        if (_tokenCounter >= 256) {
            delete token;
            std::cerr << "Tokenizer overflow" << std::endl;
            return false;
        }
        _tokenArray[_tokenCounter] = token;
        _tokenCounter++;
        return true;
    }

    void ClearArray() {
        for (int i = 0; i < _tokenCounter; i++) {
            delete _tokenArray[i];
        }
        _tokenCounter = 0;
    }

public:
    ~Tokenizer() {
        ClearArray();
    }

    bool Tokenize(const std::string &expression) {

        const size_t len = expression.length();
        int counter = 0;

        ClearArray();

        while (counter < len) {

            char current = expression[counter];

            //check for number
            if (isdigit(current)) {
                std::string temp;
                temp += current;
                for (int i = counter + 1; i < len; i++) {

                    if (isdigit(expression[i])) {
                        temp += expression[i];
                    }else if (expression[i] == '.') {
                        temp += expression[i];
                    }else break;

                    counter++;
                }
                const auto token = new TToken(TTokenType::NUMBER, temp);
                if (!AddToken(token)) return false;
            }

            //check for operator
            else if (current == '+' || current == '-' || current == '*' || current == '/' || current == '^') {
                const auto token = new TToken(TTokenType::OPERATOR, std::string(1, current));
                if (!AddToken(token)) return false;
            }

            //check for variable or function
            else if (std::isalpha(current)) {

                std::string temp;
                temp += current;
                for (int i = counter + 1; i < len; i++) {

                    if (std::isalpha(expression[i])) {
                        temp += expression[i];
                    }else break;

                    counter++;
                }

                if (temp == "ln" || temp == "log" || temp == "exp") {
                    const auto token = new TToken(TTokenType::FUNCTION, temp);
                    if (!AddToken(token)) return false;
                }else {
                    const auto token = new TToken(TTokenType::VARIABLE, temp);
                    if (!AddToken(token)) return false;
                }
            }

            //check for brackets
            else if (current == '(' || current == ')') {

                if (current == '(') {
                    const auto token = new TToken(TTokenType::LEFT_BRACKET, std::string(1, current));
                    if (!AddToken(token)) return false;
                }else {
                    const auto token = new TToken(TTokenType::RIGHT_BRACKET, std::string(1, current));
                    if (!AddToken(token)) return false;
                }
            }

            //check for space
            else if (current == ' '){}


            else {
                std::cout << "Invalid token at: " << expression[counter] << std::endl;
                return false;
            }

            //Traverse
            counter++;
        }
        return true;
    }

    //Getters

    TToken* GetToken(int index) const {
        if (index < 0 || index >= _tokenCounter) return nullptr;
        return _tokenArray[index];
    }

    int GetTokenCount() const {
        return _tokenCounter;
    }
};


#endif //IKT203_PORTFOLIO_TTOKENIZER_H
