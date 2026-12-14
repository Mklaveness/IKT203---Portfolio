//
// Created by Sander on 12/6/2026.
//

#include "Calculator.h"


//Set Variable in AVLTree
void Calculator::SetVariable(const std::string &varName, double value) {
    auto *valuePtr = new double(value);
    avlTree.Insert(varName, valuePtr);
}

//Get Variable from AVLTree
const double *Calculator::GetVariable(const std::string &varName) const {
    return avlTree.Search(varName);
}

double Calculator::Calculate(const std::string &expression) {

    TExpressionTree expTree;
    TParser parser;


    if (!parser.Parse(avlTree, expTree, expression)) throw std::runtime_error("Invalid expression");

    return expTree.Evaluate();
}
