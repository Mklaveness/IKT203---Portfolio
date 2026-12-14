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

#endif //IKT203_PORTFOLIO_TTOKEN_H
