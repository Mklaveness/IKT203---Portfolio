#ifndef IKT203_PORTFOLIO_TEXPRESSIONTREE_H
#define IKT203_PORTFOLIO_TEXPRESSIONTREE_H
#include "../Parsing/TToken.h"
#include <string>
#include <iostream>


class TExpressionTree {

    struct TNode {
        TTokenType _type;
        std::string* _value;
        TNode* _left;
        TNode* _right;

        //Node constructor
        TNode(const TTokenType &type, std::string* value) :
        _type(type), _value(value), _left(nullptr), _right(nullptr) {}
    };


    TNode* _root = nullptr;
    TNode* _nodeArray[256] = {};
    int _nodeCounter = 0;



    friend class TParser;

    TNode* CreateNode(TTokenType type, std::string* value, TNode* left = nullptr, TNode* right = nullptr);

    void SetRoot(TNode* root);

    static double RecursiveEvaluation(const TNode* node);

    void cleanUp();


    public:

    TExpressionTree() = default;
    ~TExpressionTree() {
        cleanUp();
    }

    TExpressionTree(const TExpressionTree&) = delete;
    TExpressionTree& operator=(const TExpressionTree&) = delete;

    double Evaluate() {
        return RecursiveEvaluation(_root);
    }
};



#endif //IKT203_PORTFOLIO_TEXPRESSIONTREE_H
