#ifndef CH13_NODE_H
#define CH13_NODE_H

// One node of a binary search tree. The key decides where the
// node sits in the tree, and the value is the information
// stored under that key. The size is the number of nodes in
// the subtree rooted here, the node itself included, so a new
// node, which has no children yet, starts with a size of 1.
template<typename Key, typename Value>
struct Node {
    Key key;
    Value value;
    int size{1};
    Node<Key, Value>* left{};
    Node<Key, Value>* right{};

    Node(Key k, Value v) {
        this->key = k;
        this->value = v;
    }
};

#endif
