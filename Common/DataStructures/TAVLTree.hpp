#pragma once

#include <algorithm>
#include "TStack.hpp"

template <typename K, typename V>
class TAVLTree {
    struct TNode {
        K key;
        V* value;
        TNode* left;
        TNode* right;
        int height;

        //Node constructor
        TNode(const K &key, V* value) :
        key(key), value(value), left(nullptr), right(nullptr), height(0) {}
    };

    TNode* root = nullptr;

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
    //Time:O(log n)
    //Space O(log n)
    void Insert(const K &key, V* value);

    //Node Search
    //Time:O(log n)
    //Space O(1)
    const V* Search(const K &key) const;
};

template <typename K, typename V>
TAVLTree<K, V>::~TAVLTree() {
    RecursiveDeletion(root);
}

template <typename K, typename V>
void TAVLTree<K, V>::RecursiveDeletion(TNode* current) {
    if (current == nullptr) {
        return;
    }

    RecursiveDeletion(current->left);
    RecursiveDeletion(current->right);

    delete current->value;
    delete current;
}

template <typename K, typename V>
int TAVLTree<K, V>::GetHeight(TNode* current) {
    if (current == nullptr) {
        return -1;
    }
    return current->height;
}

template <typename K, typename V>
int TAVLTree<K, V>::GetBalanceFactor(TNode* current) {
    if (current == nullptr) {
        return -1;
    }
    return GetHeight(current->right) - GetHeight(current->left);
}

template <typename K, typename V>
void TAVLTree<K, V>::UpdateHeight(TNode* current) {
    if (current == nullptr) {
        return;
    }
    current->height = std::max(GetHeight(current->left),
        GetHeight(current->right)) + 1;
}

template <typename K, typename V>
TAVLTree<K, V>::TNode* TAVLTree<K, V>::RotateRight(TNode* current) {
    //Node definitions
    TNode* x = current;
    TNode* y = current->left;
    TNode* z = y->right;

    //rotation
    y->right = x;
    x->left = z;

    //update the heights
    UpdateHeight(x);
    UpdateHeight(y);

    return y;
}

template <typename K, typename V>
TAVLTree<K, V>::TNode* TAVLTree<K, V>::RotateLeft(TNode* current) {
    //Node definitions
    TNode* x = current;
    TNode* y = current->right;
    TNode* z = y->left;

    //rotation
    y->left = x;
    x->right = z;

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
    if (GetBalanceFactor(current) <= -2 && GetBalanceFactor(current->left) <= 0) {
        return RotateRight(current);
    }
    //LR
    if (GetBalanceFactor(current) <= -2 && GetBalanceFactor(current->left) > 0) {
        TNode* y = RotateLeft(current->left);
        current->left = y;
        return RotateRight(current);
    }
    //RR
    if (GetBalanceFactor(current) >= 2 && GetBalanceFactor(current->right) >= 0) {
        return RotateLeft(current);
    }
    //RL
    if (GetBalanceFactor(current) >= 2 && GetBalanceFactor(current->right) < 0) {
        TNode* y = RotateRight(current->right);
        current->right = y;
        return RotateLeft(current);
    }
    return current;
}

template <typename K, typename V>
void TAVLTree<K, V>::Insert(const K &key, V* value) {

    // if tree is empty
    if (root == nullptr) {
        root = new TNode(key, value);
        return;
    }

    TNode* current = root;
    TStack<TNode> balanceStack;

    while (current != nullptr) {

        //Check if key is the same and replace value
        if (current->key == key) {
            if (current->value == value) return;
            delete current->value;
            current->value = value;
            return;
        }

        //check if key is larger or smaller and move to next node / insert new node in final position
        if (current->key < key) {
            if (current->right == nullptr) {
                current->right = new TNode(key, value);
                balanceStack.Push(current);
                break;
            }
            balanceStack.Push(current);
            current = current->right;
        }
        else if (current->key > key) {
            if (current->left == nullptr) {
                current->left = new TNode(key, value);
                balanceStack.Push(current);
                break;
            }
            balanceStack.Push(current);
            current = current->left;
        }
    }

    while (!balanceStack.IsEmpty()) {
        current = balanceStack.Peek();
        if (current == root) {
            root = Rebalance(current);
            return;
        }
        balanceStack.Pop();
        TNode* parent = balanceStack.Peek();

        TNode* temp = Rebalance(current);

        if (parent->left == current) {
            parent->left = temp;
        }
        else {
            parent->right = temp;
        }
    }
}

template <typename K, typename V>
const V* TAVLTree<K, V>::Search(const K &key) const {

    TNode* current = root;

    while (current != nullptr) {

        if (current->key == key) {
            return current->value;
        }

        if (current->key < key) {
            current = current->right;
        }
        else if (current->key > key) {
            current = current->left;
        }
    }
    return nullptr;
}

