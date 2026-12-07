#ifndef CH14_NODE_H
#define CH14_NODE_H

// One node of a 2-3 tree. A 2-node holds one key and has two
// children, and a 3-node holds two keys and has three. The
// arrays have room for one more key and one more child, so
// that a node can be a temporary 4-node for the moment
// between receiving a third key and being split. In a leaf,
// every child pointer is nullptr.
template<typename Key, typename Value>
struct Node {
    int n{0};                        // the number of keys
    Key key[3]{};
    Value value[3]{};
    Node<Key, Value>* child[4]{};

    Node() = default;
    Node(Key k, Value v) {
        this->n = 1;
        this->key[0] = k;
        this->value[0] = v;
    }

    bool is_leaf() const {
        return child[0] == nullptr;
    }
};

#endif
