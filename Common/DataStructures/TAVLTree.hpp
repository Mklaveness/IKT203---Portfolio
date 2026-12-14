#pragma once

#include <algorithm>
#include "TStack.hpp"

template <typename K, typename V>
class TAVLTree {
    struct TNode {
        K _key;
        V* _value;
        TNode* _left;
        TNode* _right;
        int _height;

        //Node constructor
        TNode(const K &key, V* value) :
        _key(key), _value(value), _left(nullptr), _right(nullptr), _height(0) {}
    };

    TNode* _root = nullptr;

    //cleanup helper
    void RecursiveDeletion(TNode* current);

    //Height and balance factor
    static int GetHeight(TNode* current);

    int GetBalanceFactor(TNode* current);

    void UpdateHeight(TNode* current);

    //AVL rotations
    TNode* RotateRight(TNode* current);

    TNode* RotateLeft(TNode* current);

    //Rebalancing
    TNode* Rebalance(TNode* current);

public:
    //constructor
    TAVLTree() = default;

    //destructor
    ~TAVLTree();

    TAVLTree(const TAVLTree&) = delete;
    TAVLTree& operator=(const TAVLTree&) = delete;

    //Node Insertion
    void Insert(const K &key, V* value);

    //Node Search
    const V* Search(const K &key) const;
};

template <typename K, typename V>
TAVLTree<K, V>::~TAVLTree() {
    RecursiveDeletion(_root);
}

template <typename K, typename V>
void TAVLTree<K, V>::RecursiveDeletion(TNode* current) {
    if (current == nullptr) {
        return;
    }

    RecursiveDeletion(current->_left);
    RecursiveDeletion(current->_right);

    delete current->_value;
    delete current;
}

template <typename K, typename V>
int TAVLTree<K, V>::GetHeight(TNode* current) {
    if (current == nullptr) {
        return -1;
    }
    return current->_height;
}

template <typename K, typename V>
int TAVLTree<K, V>::GetBalanceFactor(TNode* current) {
    if (current == nullptr) {
        return -1;
    }
    return GetHeight(current->_right) - GetHeight(current->_left);
}

template <typename K, typename V>
void TAVLTree<K, V>::UpdateHeight(TNode* current) {
    if (current == nullptr) {
        return;
    }
    current->_height = std::max(GetHeight(current->_left),
        GetHeight(current->_right)) + 1;
}

template <typename K, typename V>
TAVLTree<K, V>::TNode* TAVLTree<K, V>::RotateRight(TNode* current) {
    //Node definitions
    TNode* x = current;
    TNode* y = current->_left;
    TNode* z = y->_right;

    //rotation
    y->_right = x;
    x->_left = z;

    //update the heights
    UpdateHeight(x);
    UpdateHeight(y);

    return y;
}

template <typename K, typename V>
TAVLTree<K, V>::TNode* TAVLTree<K, V>::RotateLeft(TNode* current) {
    //Node definitions
    TNode* x = current;
    TNode* y = current->_right;
    TNode* z = y->_left;

    //rotation
    y->_left = x;
    x->_right = z;

    //update the heights
    UpdateHeight(x);
    UpdateHeight(y);

    return y;
}


template <typename K, typename V>

TAVLTree<K, V>::TNode* TAVLTree<K, V>::Rebalance(TNode* current) {

    if (current == nullptr) {
        return nullptr;
    }

    //update the height
    UpdateHeight(current);

    //LL
    if (GetBalanceFactor(current) <= -2 && GetBalanceFactor(current->_left) <= 0) {
        return RotateRight(current);
    }
    //LR
    if (GetBalanceFactor(current) <= -2 && GetBalanceFactor(current->_left) > 0) {
        TNode* y = RotateLeft(current->_left);
        current->_left = y;
        return RotateRight(current);
    }
    //RR
    if (GetBalanceFactor(current) >= 2 && GetBalanceFactor(current->_right) >= 0) {
        return RotateLeft(current);
    }
    //RL
    if (GetBalanceFactor(current) >= 2 && GetBalanceFactor(current->_right) < 0) {
        TNode* y = RotateRight(current->_right);
        current->_right = y;
        return RotateLeft(current);
    }
    return current;
}

template <typename K, typename V>
void TAVLTree<K, V>::Insert(const K &key, V* value) {

    // if tree is empty
    if (_root == nullptr) {
        _root = new TNode(key, value);
        return;
    }

    TNode* current = _root;
    TStack<TNode> balanceStack;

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
                current->_right = new TNode(key, value);
                balanceStack.Push(current);
                break;
            }
            balanceStack.Push(current);
            current = current->_right;
        }
        else if (current->_key > key) {
            if (current->_left == nullptr) {
                current->_left = new TNode(key, value);
                balanceStack.Push(current);
                break;
            }
            balanceStack.Push(current);
            current = current->_left;
        }
    }

    while (!balanceStack.IsEmpty()) {
        current = balanceStack.Peek();
        if (current == _root) {
            _root = Rebalance(current);
            return;
        }
        balanceStack.Pop();
        TNode* parent = balanceStack.Peek();

        TNode* temp = Rebalance(current);

        if (parent->_left == current) {
            parent->_left = temp;
        }
        else {
            parent->_right = temp;
        }
    }
}

template <typename K, typename V>
const V* TAVLTree<K, V>::Search(const K &key) const {

    TNode* current = _root;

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

