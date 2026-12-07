#ifndef CH14_TWO_THREE_TREE_H
#define CH14_TWO_THREE_TREE_H

#include <string>
#include <vector>
#include "Node.h"

// A 2-3 tree of key-value pairs. As in Chapter 13, most
// operations are a public function that the user calls and a
// private one that works on one subtree.
template<typename Key, typename Value>
class TwoThreeTree {
private:
    Node<Key, Value>* root{};

    int position(const Node<Key, Value>* x, Key key) const;
    void put(Node<Key, Value>* x, Key key, Value value);
    void delete_any(Node<Key, Value>* x, Key key);
    void insert_key(Node<Key, Value>* x, int i, Key key,
                    Value value, Node<Key, Value>* right);
    void remove_key(Node<Key, Value>* x, int i);
    void split(Node<Key, Value>* x, int i);
    void merge(Node<Key, Value>* x, int i);
    void fix(Node<Key, Value>* x, int i);
    void inorder(const Node<Key, Value>* x) const;
    void levels(const Node<Key, Value>* x, int depth,
                std::vector<std::string>& out) const;
    int size(const Node<Key, Value>* x) const;
    int node_count(const Node<Key, Value>* x) const;
    bool is_valid(const Node<Key, Value>* x, const Key* low,
                  const Key* high, int depth,
                  int& leaf_depth) const;
    void delete_tree(Node<Key, Value>* x);
    Node<Key, Value>* copy_tree(const Node<Key, Value>* x);

public:
    TwoThreeTree() = default;
    TwoThreeTree(const TwoThreeTree& src);
    TwoThreeTree& operator=(const TwoThreeTree& src);
    TwoThreeTree(TwoThreeTree&& src) noexcept;
    TwoThreeTree& operator=(TwoThreeTree&& src) noexcept;
    ~TwoThreeTree();

    Value get(Key key) const;
    bool contains(Key key) const;
    void put(Key key, Value value);
    void delete_any(Key key);
    int size() const;
    int height() const;
    int node_count() const;
    bool is_valid() const;
    void inorder() const;
    std::string levels() const;
};

#include "TwoThreeTree.tpp"

#endif
