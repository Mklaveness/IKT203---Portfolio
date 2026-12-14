//
// Created by roblo on 12/13/2026.
//

#ifndef IKT203_PORTFOLIO_TPARSER_H
#define IKT203_PORTFOLIO_TPARSER_H
#include "Tokenizer.h"
#include "../Trees/TExpressionTree.h"
#include "../Trees/TAVLTree.h"

class TParser {

    Tokenizer _tokenizer;
    TStack<TExpressionTree::TNode> _numberStack;
    TStack<TToken> _operatorStack;


    int GetOperatorPriority(){}
    bool IsRightToLeft() {

    }
    bool ProcessOperator(){}

public:

    bool Parse(TAVLTree<std::string, double> &avlTree, TExpressionTree &expTree){}

};


#endif //IKT203_PORTFOLIO_TPARSER_H
