#ifndef CH15_RED_BLACK_TREE_H
#define CH15_RED_BLACK_TREE_H

#include <initializer_list>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "Node.h"

// A left-leaning red-black tree of key-value pairs. It is a
// binary search tree, so it searches as in Chapter 13, and
// put and the deletions keep it balanced with rotations and
// colour flips.
template<typename Key, typename Value>
class RedBlackTree {
private:
    Node<Key, Value>* root{};

    bool is_red(const Node<Key, Value>* x) const;
    Node<Key, Value>* rotate_left(Node<Key, Value>* h);
    Node<Key, Value>* rotate_right(Node<Key, Value>* h);
    void flip_colors(Node<Key, Value>* h);
    Node<Key, Value>* put(Node<Key, Value>* x,
                          Key key, Value value);
    Node<Key, Value>* fix_up(Node<Key, Value>* h);
    Node<Key, Value>* move_red_left(Node<Key, Value>* h);
    Node<Key, Value>* move_red_right(Node<Key, Value>* h);
    Node<Key, Value>* delete_min(Node<Key, Value>* h);
    Node<Key, Value>* delete_any(Node<Key, Value>* h,
                                 Key key);
    Node<Key, Value>* find_min(Node<Key, Value>* x) const;
    int size(const Node<Key, Value>* x) const;
    int height(const Node<Key, Value>* x) const;
    int red_count(const Node<Key, Value>* x) const;
    bool is_valid(const Node<Key, Value>* x, const Key* low,
                  const Key* high, int blacks,
                  int& path_blacks) const;
    void levels(const Node<Key, Value>* x, int depth,
                std::vector<std::string>& out) const;
    void delete_tree(Node<Key, Value>* x);
    Node<Key, Value>* copy_tree(const Node<Key, Value>* x);

public:
    RedBlackTree() = default;
    RedBlackTree(
        std::initializer_list<std::pair<Key, Value>> list);
    RedBlackTree(const RedBlackTree& src);
    RedBlackTree& operator=(const RedBlackTree& src);
    RedBlackTree(RedBlackTree&& src) noexcept;
    RedBlackTree& operator=(RedBlackTree&& src) noexcept;
    ~RedBlackTree();

    Value get(Key key) const;
    bool contains(Key key) const;
    void put(Key key, Value value);
    Key find_min() const;
    void delete_min();
    void delete_any(Key key);
    int size() const;
    int height() const;
    int red_count() const;
    bool is_valid() const;
    std::string levels() const;
};

#include "RedBlackTree.tpp"

#endif
