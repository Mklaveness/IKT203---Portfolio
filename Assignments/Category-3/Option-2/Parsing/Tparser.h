//
// Created by Sander on 12/13/2026.
//

#ifndef IKT203_PORTFOLIO_TPARSER_H
#define IKT203_PORTFOLIO_TPARSER_H
#include "Tokenizer.h"
#include "../Common/DataStructures/TStack.hpp"
#include "../Trees/TExpressionTree.h"
#include "../Trees/TAVLTree.h"
#include <stdexcept>

class TParser {

    Tokenizer _tokenizer;
    TStack<TExpressionTree::TNode> _operandStack;
    TStack<TToken> _operatorStack;


    static int GetOperatorPriority(const TToken &operatorToken) {
        if (operatorToken.GetValue() == "+" || operatorToken.GetValue() == "-") {
            return 1;
        }
        if (operatorToken.GetValue() == "*" || operatorToken.GetValue() == "/") {
            return 2;
        }
        if (operatorToken.GetValue() == "^") {
            return 3;
        }
        throw std::runtime_error("Unknown operator");
    }

    static bool IsRightToLeft(const TToken &operatorToken) {
        if (operatorToken.GetValue() == "^") {
            return true;
        }
        return false;
    }

    bool ProcessOperator(TExpressionTree &expTree) {

        if (_operandStack.IsEmpty() || _operatorStack.IsEmpty()) {
            return false;
        }

        if (_operatorStack.Peek()->GetType() == TTokenType::FUNCTION) {

            TToken *op = _operatorStack.Pop();

            TExpressionTree::TNode *left = _operandStack.Pop();
            if (TExpressionTree::TNode *newNode = expTree.CreateNode(op->GetType(), new std::string(op->GetValue()), left)) {
                _operandStack.Push(newNode);
                return true;
            }
        } else if (_operatorStack.Peek()->GetType() == TTokenType::OPERATOR) {

            TToken *op = _operatorStack.Pop();

            TExpressionTree::TNode *right = _operandStack.Pop();

            if (_operandStack.IsEmpty()) {
                return false;
            }
            TExpressionTree::TNode *left = _operandStack.Pop();

            if (TExpressionTree::TNode *newNode = expTree.CreateNode(op->GetType(), new std::string(op->GetValue()), left, right)) {
                _operandStack.Push(newNode);
                return true;
            }
        }
        return false;
    }

public:

    bool Parse(const TAVLTree<std::string, double> &avlTree,  TExpressionTree &expTree, const std::string &expression) {
        if (!_tokenizer.Tokenize(expression)) return false;

        for (int i = 0; i < _tokenizer.GetTokenCount(); i++) {
            TToken* token = _tokenizer.GetToken(i);

            if (token->GetType() == TTokenType::NUMBER) {
               TExpressionTree::TNode *newNode = expTree.CreateNode(token->GetType(), new std::string(token->GetValue()));
                if (newNode == nullptr) return false;
                _operandStack.Push(newNode);
            }


            if (token->GetType() == TTokenType::VARIABLE) {
                const double *value = avlTree.Search(token->GetValue());
                if (value == nullptr) return false;
                TExpressionTree::TNode *newNode = expTree.CreateNode(TTokenType::NUMBER, new std::string(std::to_string(*value)));
                if (newNode == nullptr) return false;
                _operandStack.Push(newNode);
            }


            if (token->GetType() == TTokenType::OPERATOR) {

                while (!_operatorStack.IsEmpty()) {
                    if (_operatorStack.Peek()->GetType() == TTokenType::LEFT_BRACKET) {
                        break;
                    }
                    if (GetOperatorPriority(*token) > GetOperatorPriority(*_operatorStack.Peek())) {
                        break;
                    }
                    if (GetOperatorPriority(*token) == GetOperatorPriority(*_operatorStack.Peek())) {
                        if (IsRightToLeft(*token)) {
                            break;
                        }
                        if (!ProcessOperator(expTree)) return false;
                    }
                    else if (GetOperatorPriority(*token) < GetOperatorPriority(*_operatorStack.Peek())) {
                        if (!ProcessOperator(expTree)) return false;
                    }
                }
                _operatorStack.Push(token);
            }


            if (token->GetType() == TTokenType::LEFT_BRACKET) {
                _operatorStack.Push(token);
            }


            if (token->GetType() == TTokenType::RIGHT_BRACKET) {
                while (!_operatorStack.IsEmpty() && _operatorStack.Peek()->GetType() != TTokenType::LEFT_BRACKET) {
                    if (!ProcessOperator(expTree)) return false;
                }
                if (_operatorStack.IsEmpty()) {
                    return false;
                }
                _operatorStack.Pop();
                if (!_operatorStack.IsEmpty() && _operatorStack.Peek()->GetType() == TTokenType::FUNCTION) {
                    if (!ProcessOperator(expTree)) return false;
                }
            }


            if (token->GetType() == TTokenType::FUNCTION) {
                _operatorStack.Push(token);
            }
        }

        
        while (!_operatorStack.IsEmpty()) {
            if (_operatorStack.Peek()->GetType() == TTokenType::LEFT_BRACKET) {
                return false;
            }
           if (!ProcessOperator(expTree)) return false;
        }

        if (_operandStack.IsEmpty()) return false;

        TExpressionTree::TNode* root = _operandStack.Pop();

        if (!_operandStack.IsEmpty()) return false;

        expTree.SetRoot(root);
        return true;
    }
};


#endif //IKT203_PORTFOLIO_TPARSER_H
