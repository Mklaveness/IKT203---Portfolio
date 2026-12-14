#ifndef IKT203_PORTFOLIO_TPARSER_H
#define IKT203_PORTFOLIO_TPARSER_H
#include "TTokenizer.h"
#include "../Common/DataStructures/TStack.hpp"
#include "../Trees/TExpressionTree.h"
#include "DataStructures/TAVLTree.hpp"
#include <stdexcept>

class TParser {

    TTokenizer _tokenizer;
    TStack<TExpressionTree::TNode> _operandStack;
    TStack<TToken> _operatorStack;


    static int GetOperatorPriority(const TToken &operatorToken);

    static bool IsRightToLeft(const TToken &operatorToken);

    bool ProcessOperator(TExpressionTree &expTree);

public:

    bool Parse(const TAVLTree<std::string, double> &avlTree,  TExpressionTree &expTree, const std::string &expression);
};


#endif //IKT203_PORTFOLIO_TPARSER_H
