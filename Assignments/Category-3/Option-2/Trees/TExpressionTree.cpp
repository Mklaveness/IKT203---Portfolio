#include "TExpressionTree.h"
#include <cmath>
#include <stdexcept>

// Creates a new node within the expression tree
TExpressionTree::TNode* TExpressionTree::CreateNode(TTokenType type, std::string* value, TNode* left, TNode* right) {

    if (nodeCounter >= 256) {
        std::cout << "nodeArray is full" << std::endl;
        delete value;
        return nullptr;
    }

    TNode* newNode = new TNode(type, value);

    //set optional children
    newNode->left = left;
    newNode->right = right;


    nodeArray[nodeCounter] = newNode;
    nodeCounter++;
    return newNode;
}


// Set the root of the tree
void TExpressionTree::SetRoot(TNode* newRoot) {
    root = newRoot;
}

// Recursive function to calculate the values
double TExpressionTree::RecursiveEvaluation(const TNode* node) {

    if (node == nullptr || node->value == nullptr) {
        throw std::invalid_argument("node or value is null");
    }

    if (node->type == TTokenType::NUMBER) {
        return std::stod(*node->value);
    }

    if (node->type == TTokenType::OPERATOR) {

        switch ((*node->value)[0]) {
            case '+':
                return RecursiveEvaluation(node->left) + RecursiveEvaluation(node->right);
            case '-':
                return RecursiveEvaluation(node->left) - RecursiveEvaluation(node->right);
            case '*':
                return RecursiveEvaluation(node->left) * RecursiveEvaluation(node->right);
            case '/':
                return RecursiveEvaluation(node->left) / RecursiveEvaluation(node->right);
            case '^':
                return std::pow(RecursiveEvaluation(node->left), RecursiveEvaluation(node->right));
            default: throw std::runtime_error("Unknown operator");
        }
    }


    if (node->type == TTokenType::FUNCTION) {
        if (*node->value == "ln") {
            return std::log(RecursiveEvaluation(node->left));
        }
        if (*node->value == "log") {
            return std::log10(RecursiveEvaluation(node->left));
        }
        if (*node->value == "exp") {
            return std::exp(RecursiveEvaluation(node->left));
        }
        throw std::runtime_error("Unknown function");
    }

    throw std::runtime_error("Unsupported Type");
}

// delete cleanup
void TExpressionTree::cleanUp() {
    for (int i = 0; i < nodeCounter; i++) {
        delete nodeArray[i]->value;
        delete nodeArray[i];
    }
    nodeCounter = 0;
    root = nullptr;
}