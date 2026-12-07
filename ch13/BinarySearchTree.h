#ifndef CH13_BINARY_SEARCH_TREE_H
#define CH13_BINARY_SEARCH_TREE_H

#include <initializer_list>
#include <utility>
#include "Node.h"

// A binary search tree of key-value pairs. Almost every
// operation is a pair of functions: a public one that the
// user calls, and a private one that does the work on one
// subtree and calls itself on the subtrees below it.
template<typename Key, typename Value>
class BinarySearchTree {
private:
    Node<Key, Value>* root{};

    Node<Key, Value>* put(Node<Key, Value>* x,
                          Key key, Value value);
    Node<Key, Value>* find_min(Node<Key, Value>* x);
    Node<Key, Value>* find_max(Node<Key, Value>* x);
    int rank(Node<Key, Value>* x, Key key);
    Node<Key, Value>* delete_min(Node<Key, Value>* x);
    Node<Key, Value>* delete_any(Node<Key, Value>* x,
                                 Key key);
    void inorder(Node<Key, Value>* x);
    void preorder(Node<Key, Value>* x);
    void postorder(Node<Key, Value>* x);
    int size(Node<Key, Value>* x) const;
    int height(Node<Key, Value>* x) const;
    void delete_tree(Node<Key, Value>* x);
    Node<Key, Value>* copy_tree(Node<Key, Value>* x);

public:
    BinarySearchTree() = default;
    BinarySearchTree(
        std::initializer_list<std::pair<Key, Value>> list);
    BinarySearchTree(const BinarySearchTree& src);
    BinarySearchTree& operator=(const BinarySearchTree& src);
    BinarySearchTree(BinarySearchTree&& src) noexcept;
    BinarySearchTree& operator=(
        BinarySearchTree&& src) noexcept;
    ~BinarySearchTree();

    Value get(Key key);
    bool contains(Key key);
    void put(Key key, Value value);
    Key find_min();
    Key find_max();
    int rank(Key key);
    void delete_min();
    void delete_any(Key key);
    int size() const;
    int height() const;
    void inorder();
    void preorder();
    void postorder();
};

#include "BinarySearchTree.tpp"

#endif
