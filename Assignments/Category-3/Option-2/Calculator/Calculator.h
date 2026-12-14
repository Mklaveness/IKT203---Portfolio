//
// Created by Sander on 12/6/2026.
//

#ifndef IKT203_PORTFOLIO_TCALCULATOR_H
#define IKT203_PORTFOLIO_TCALCULATOR_H
#include "../Trees/TAVLTree.h"
#include "../Trees/TExpressionTree.h"
#include "../Parsing/Tparser.h"


class Calculator {

    TAVLTree<std::string, double> avlTree;


public:
    Calculator() = default;

    void SetVariable(const std::string &varName, double value);
    const double *GetVariable(const std::string &varName) const;
    double Calculate(const std::string &expression);

};

#endif //IKT203_PORTFOLIO_TCALCULATOR_H
