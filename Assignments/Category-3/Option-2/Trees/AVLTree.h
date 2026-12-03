//
// Created by Sander on 12/3/2026.
//

#ifndef IKT203_PORTFOLIO_AVLTREE_H
#define IKT203_PORTFOLIO_AVLTREE_H
#include <algorithm>

template <typename K, typename V>
class TAVLTree {
    struct TNode {
        K _key;
        V* _value;
        Node* _left;
        Node* _right;
        int _height;

        //Node constructor
        Node(const K &key, V* value) :
        _key(key), _value(value), _left(nullptr), _right(nullptr), _height(0) {}
    };

    Node* _root = nullptr;

    //cleanup helper
    void RecursiveDeletion(Node* current) {
        if (current == nullptr) {
            return;
        }

        RecursiveDeletion(current->_left);
        RecursiveDeletion(current->_right);

        delete current->_value;
        delete current;
    }

    //Height and balance factor
    int GetHeight(Node* current) {
        if (current == nullptr) {
            return -1;
        }
        return current->_height;
    }

    int GetBalanceFactor(Node* current) {
        if (current == nullptr) {
            return -1;
        }
        return GetHeight(current->_right) - GetHeight(current->_left);
    }

    void UpdateHeight(Node* current) {
        if (current == nullptr) {
            return;
        }
        current->_height = std::max(GetHeight(current->_left),
            GetHeight(current->_right)) + 1;
    }

    //AVL rotations
    Node* RotateRight(Node* current) {
        //Node definitions
        Node* x = current;
        Node* y = current->_left;
        Node* z = y->_right;

        //rotation
        y->_right = x;
        x->_left = z;

        //update the heights
        UpdateHeight(x);
        UpdateHeight(y);

        return y;
    }

    Node* RotateLeft(Node* current) {
        //Node definitions
        Node* x = current;
        Node* y = current->_right;
        Node* z = y->_left;

        //rotation
        y->_left = x;
        x->_right = z;

        //update the heights
        UpdateHeight(x);
        UpdateHeight(y);

        return y;
    }

    //Rebalancing
    Node* Rebalance(Node* current) {

    }

public:
    //constructor
    AVLTree() = default;

    //destructor
    ~AVLTree() {
        RecursiveDeletion(_root);
    }

    //Node Insertion
    void Insert(const K &key, V* value) {

        // if tree is empty
        if (_root == nullptr) {
            _root = new Node(key, value);
            return;
        }

        Node* current = _root;

        while (current != nullptr) {

            //Check if key is the same and replace value
            if (current->_key == key) {
                if (current->_value == value) return;
                delete current->_value;
                current->_value = value;
                return;
            }

            //check if key is larger or smaller and move to next node / insert new node in final position
            if (current->_key < key) {
                if (current->_right == nullptr) {
                    current->_right = new Node(key, value);
                    return;
                }
                current = current->_right;
            }
            else if (current->_key > key) {
                if (current->_left == nullptr) {
                    current->_left = new Node(key, value);
                    return;
                }
                current = current->_left;
            }
        }

    }

    //Node Search
    const V* Search(const K &key) const {

        Node* current = _root;

        while (current != nullptr) {

            if (current->_key == key) {
                return current->_value;
            }

            if (current->_key < key) {
                current = current->_right;
            }
            else if (current->_key > key) {
                current = current->_left;
            }
        }
        return nullptr;
    }
};


#endif //IKT203_PORTFOLIO_AVLTREE_H