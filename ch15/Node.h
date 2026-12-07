#ifndef CH15_NODE_H
#define CH15_NODE_H

// The two colours. The colour of a node is the colour of the
// link that comes into it from its parent, so a red node is
// the smaller key of a 3-node, glued to the larger key above.
constexpr bool RED = true;
constexpr bool BLACK = false;

// One node of a red-black tree: the node of Chapter 13 with
// one more field, the colour of the link from its parent.
template<typename Key, typename Value>
struct Node {
    Key key;
    Value value;
    int size{1};
    Node<Key, Value>* left{};
    Node<Key, Value>* right{};
    bool color;

    Node(Key k, Value v, bool color) {
        this->key = k;
        this->value = v;
        this->color = color;
    }
};

#endif
