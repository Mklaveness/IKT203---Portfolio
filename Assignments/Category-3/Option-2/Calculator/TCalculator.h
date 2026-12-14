#ifndef IKT203_PORTFOLIO_TCALCULATOR_H
#define IKT203_PORTFOLIO_TCALCULATOR_H
#include "DataStructures/TAVLTree.hpp"
#include <string>


class TCalculator {

    TAVLTree<std::string, double> avlTree;


public:
    TCalculator() = default;

    void SetVariable(const std::string &varName, double value);
    const double *GetVariable(const std::string &varName) const;
    double Calculate(const std::string &expression);

};

#endif //IKT203_PORTFOLIO_TCALCULATOR_H
