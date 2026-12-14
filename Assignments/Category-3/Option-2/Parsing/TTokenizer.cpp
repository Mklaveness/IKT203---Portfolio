#include "TTokenizer.h"


// Add a token
bool TTokenizer::AddToken(TToken* token) {
    if (_tokenCounter >= 256) {
        delete token;
        std::cerr << "Tokenizer overflow" << std::endl;
        return false;
    }
    _tokenArray[_tokenCounter] = token;
    _tokenCounter++;
    return true;
}

// clear the array
void TTokenizer::ClearArray() {
    for (int i = 0; i < _tokenCounter; i++) {
        delete _tokenArray[i];
    }
    _tokenCounter = 0;
}


//Tokenize
bool TTokenizer::Tokenize(const std::string &expression) {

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

TToken* TTokenizer::GetToken(int index) const {
    if (index < 0 || index >= _tokenCounter) return nullptr;
    return _tokenArray[index];
}

int TTokenizer::GetTokenCount() const {
    return _tokenCounter;
}