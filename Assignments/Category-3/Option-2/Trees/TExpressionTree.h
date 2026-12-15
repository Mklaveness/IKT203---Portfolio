#ifndef IKT203_PORTFOLIO_TEXPRESSIONTREE_H
#define IKT203_PORTFOLIO_TEXPRESSIONTREE_H
#include "../Parsing/TToken.h"
#include <string>
#include <iostream>


class TExpressionTree {

    struct TNode {
        TTokenType type;
        std::string* value;
        TNode* left;
        TNode* right;

        //Node constructor
        TNode(const TTokenType &type, std::string* value) :
        type(type), value(value), left(nullptr), right(nullptr) {}
    };


    TNode* root = nullptr;
    TNode* nodeArray[256] = {};
    int nodeCounter = 0;



    friend class TParser;

    TNode* CreateNode(TTokenType type, std::string* value, TNode* left = nullptr, TNode* right = nullptr);

    void SetRoot(TNode* root);

    //Time O(n)
    //Space O(n)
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
        return RecursiveEvaluation(root);
    }
};



#endif //IKT203_PORTFOLIO_TEXPRESSIONTREE_H
