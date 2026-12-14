#ifndef IKT203_PORTFOLIO_TTOKEN_H
#define IKT203_PORTFOLIO_TTOKEN_H
#include <string>


enum class TTokenType {
    NUMBER,
    VARIABLE,
    OPERATOR,
    FUNCTION,
    LEFT_BRACKET,
    RIGHT_BRACKET,
};


class TToken {
    std::string value;
    TTokenType type;

public:

    TToken(const TTokenType type, std::string value) : value(std::move(value)), type(type) {}

    void SetValue(const std::string &newValue) {
        value = newValue;
    }

    std::string GetValue() const {
        return value;
    }
    TTokenType GetType() const {
        return type;
    }
};

#endif //IKT203_PORTFOLIO_TTOKEN_H
