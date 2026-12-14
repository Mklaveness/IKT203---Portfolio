#include "TExpressionTree.h"
#include <cmath>
#include <stdexcept>

// Creates a new node within the expression tree
TExpressionTree::TNode* TExpressionTree::CreateNode(TTokenType type, std::string* value, TNode* left, TNode* right) {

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


// Set the root of the tree
void TExpressionTree::SetRoot(TNode* root) {
    _root = root;
}

// Recursive function to calculate the values
double TExpressionTree::RecursiveEvaluation(const TNode* node) {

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

// delete cleanup
void TExpressionTree::cleanUp() {
    for (int i = 0; i < _nodeCounter; i++) {
        delete _nodeArray[i]->_value;
        delete _nodeArray[i];
    }
    _nodeCounter = 0;
    _root = nullptr;
}