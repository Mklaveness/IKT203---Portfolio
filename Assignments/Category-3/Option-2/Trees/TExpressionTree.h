//
// Created by Sander on 12/13/2026.
//

#ifndef IKT203_PORTFOLIO_TEXPRESSIONTREE_H
#define IKT203_PORTFOLIO_TEXPRESSIONTREE_H
#include "../Parsing/Tokenizer.h"
#include <cmath>
#include <string>
#include <iostream>
#include <stdexcept>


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

    TNode* CreateNode(TTokenType type, std::string* value, TNode* left = nullptr, TNode* right = nullptr) {

        if (_nodeCounter >= 256) {
            std::cout << "nodeArray is full" << std::endl;
            delete value;
            return nullptr;
        }

        TNode* newNode = new TNode(type, value);

        //set optional children
        newNode->_left = left;
        newNode->_right = right;


        _nodeArray[_nodeCounter] = newNode;
        _nodeCounter++;
        return newNode;
    }

    void SetRoot(TNode* root) {
        _root = root;
    }

    double RecursiveEvaluation(TNode* node) {

        if (node == nullptr || node->_value == nullptr) {
            throw std::invalid_argument("node or value is null");
        }

        if (node->_type == TTokenType::NUMBER) {
            return std::stod(*node->_value);
        }

        if (node->_type == TTokenType::OPERATOR) {

            switch ((*node->_value)[0]) {
                case '+':
                    return RecursiveEvaluation(node->_left) + RecursiveEvaluation(node->_right);
                case '-':
                    return RecursiveEvaluation(node->_left) - RecursiveEvaluation(node->_right);
                case '*':
                    return RecursiveEvaluation(node->_left) * RecursiveEvaluation(node->_right);
                case '/':
                    return RecursiveEvaluation(node->_left) / RecursiveEvaluation(node->_right);
                case '^':
                    return std::pow(RecursiveEvaluation(node->_left), RecursiveEvaluation(node->_right));
                default: throw std::runtime_error("Unknown operator");
            }
        }


        if (node->_type == TTokenType::FUNCTION) {
            if (*node->_value == "ln") {
                return std::log(RecursiveEvaluation(node->_left));
            }
            if (*node->_value == "log") {
                return std::log10(RecursiveEvaluation(node->_left));
            }
            if (*node->_value == "exp") {
                return std::exp(RecursiveEvaluation(node->_left));
            }
            throw std::runtime_error("Unknown function");
        }

        throw std::runtime_error("Unsupported Type");
    }

    void cleanUp() {
        for (int i = 0; i < _nodeCounter; i++) {
           delete _nodeArray[i]->_value;
            delete _nodeArray[i];
        }
        _nodeCounter = 0;
        _root = nullptr;
    }


    public:
    TExpressionTree() {}
    ~TExpressionTree() {
        cleanUp();
    }

    double Evaluate() {
        return RecursiveEvaluation(_root);
    }
};



#endif //IKT203_PORTFOLIO_TEXPRESSIONTREE_H
