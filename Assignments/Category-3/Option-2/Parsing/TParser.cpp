#include "TParser.h"


// get the priority of an operator in math
int TParser::GetOperatorPriority(const TToken &operatorToken) {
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

// Checks if right child or left child should be added first
bool TParser::IsRightToLeft(const TToken &operatorToken) {
    if (operatorToken.GetValue() == "^") {
        return true;
    }
    return false;
}

// Handles operators and functions and creates subtrees on the operand stack
bool TParser::ProcessOperator(TExpressionTree &expTree) {

    if (operandStack.IsEmpty() || operatorStack.IsEmpty()) {
        return false;
    }

    if (operatorStack.Peek()->GetType() == TTokenType::FUNCTION) {

        const TToken *op = operatorStack.Pop();

        TExpressionTree::TNode *left = operandStack.Pop();
        if (TExpressionTree::TNode *newNode = expTree.CreateNode(op->GetType(), new std::string(op->GetValue()), left)) {
            operandStack.Push(newNode);
            return true;
        }
    } else if (operatorStack.Peek()->GetType() == TTokenType::OPERATOR) {

        const TToken *op = operatorStack.Pop();

        TExpressionTree::TNode *right = operandStack.Pop();

        if (operandStack.IsEmpty()) {
            return false;
        }
        TExpressionTree::TNode *left = operandStack.Pop();

        if (TExpressionTree::TNode *newNode = expTree.CreateNode(op->GetType(), new std::string(op->GetValue()), left, right)) {
            operandStack.Push(newNode);
            return true;
        }
    }
    return false;
}

// Parse the actual expression and create the expression tree
bool TParser::Parse(const TAVLTree<std::string, double> &avlTree,  TExpressionTree &expTree, const std::string &expression) {
        if (!tokenizer.Tokenize(expression)) return false;

        for (int i = 0; i < tokenizer.GetTokenCount(); i++) {
            TToken* token = tokenizer.GetToken(i);

            // Check if token is Number
            if (token->GetType() == TTokenType::NUMBER) {
               TExpressionTree::TNode *newNode = expTree.CreateNode(token->GetType(), new std::string(token->GetValue()));
                if (newNode == nullptr) return false;
                operandStack.Push(newNode);
            }

            // Check if token is Variable
            if (token->GetType() == TTokenType::VARIABLE) {
                const double *value = avlTree.Search(token->GetValue());
                if (value == nullptr) return false;
                TExpressionTree::TNode *newNode = expTree.CreateNode(TTokenType::NUMBER, new std::string(std::to_string(*value)));
                if (newNode == nullptr) return false;
                operandStack.Push(newNode);
            }

            // Check if token is Operator
            if (token->GetType() == TTokenType::OPERATOR) {

                while (!operatorStack.IsEmpty()) {
                    if (operatorStack.Peek()->GetType() == TTokenType::LEFT_BRACKET) {
                        break;
                    }
                    if (GetOperatorPriority(*token) > GetOperatorPriority(*operatorStack.Peek())) {
                        break;
                    }
                    if (GetOperatorPriority(*token) == GetOperatorPriority(*operatorStack.Peek())) {
                        if (IsRightToLeft(*token)) {
                            break;
                        }
                        if (!ProcessOperator(expTree)) return false;
                    }
                    else if (GetOperatorPriority(*token) < GetOperatorPriority(*operatorStack.Peek())) {
                        if (!ProcessOperator(expTree)) return false;
                    }
                }
                operatorStack.Push(token);
            }

            // Check if token is Brackets
            if (token->GetType() == TTokenType::LEFT_BRACKET) {
                operatorStack.Push(token);
            }


            if (token->GetType() == TTokenType::RIGHT_BRACKET) {
                while (!operatorStack.IsEmpty() && operatorStack.Peek()->GetType() != TTokenType::LEFT_BRACKET) {
                    if (!ProcessOperator(expTree)) return false;
                }
                if (operatorStack.IsEmpty()) {
                    return false;
                }
                operatorStack.Pop();
                if (!operatorStack.IsEmpty() && operatorStack.Peek()->GetType() == TTokenType::FUNCTION) {
                    if (!ProcessOperator(expTree)) return false;
                }
            }


            if (token->GetType() == TTokenType::FUNCTION) {
                operatorStack.Push(token);
            }
        }


        while (!operatorStack.IsEmpty()) {
            if (operatorStack.Peek()->GetType() == TTokenType::LEFT_BRACKET) {
                return false;
            }
           if (!ProcessOperator(expTree)) return false;
        }

        if (operandStack.IsEmpty()) return false;

        TExpressionTree::TNode* root = operandStack.Pop();

        if (!operandStack.IsEmpty()) return false;

        expTree.SetRoot(root);
        return true;
    }