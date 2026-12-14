#include "TCalculator.h"
#include "../Parsing/TParser.h"
#include "../Trees/TExpressionTree.h"


//Set Variable in AVLTree
void TCalculator::SetVariable(const std::string &varName, double value) {
    auto *valuePtr = new double(value);
    avlTree.Insert(varName, valuePtr);
}

//Get Variable from AVLTree
const double *TCalculator::GetVariable(const std::string &varName) const {
    return avlTree.Search(varName);
}

double TCalculator::Calculate(const std::string &expression) {

    TExpressionTree expTree;
    TParser parser;


    if (!parser.Parse(avlTree, expTree, expression)) throw std::runtime_error("Invalid expression");

    return expTree.Evaluate();
}
