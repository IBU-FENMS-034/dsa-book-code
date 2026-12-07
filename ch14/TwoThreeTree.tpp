#include <iostream>
#include <sstream>

// ------------------------------------- the Rule of Five ----

template<typename Key, typename Value>
TwoThreeTree<Key, Value>::~TwoThreeTree() {
    delete_tree(root);
}

// Postorder: the children are freed before their parent.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::delete_tree(
        Node<Key, Value>* x) {
    if (x != nullptr) {
        for (int i = 0; i <= x->n; i++) {
            delete_tree(x->child[i]);
        }
        delete x;
    }
}

template<typename Key, typename Value>
TwoThreeTree<Key, Value>::TwoThreeTree(
        const TwoThreeTree& src) {
    root = copy_tree(src.root);
}

template<typename Key, typename Value>
TwoThreeTree<Key, Value>&
TwoThreeTree<Key, Value>::operator=(
        const TwoThreeTree& src) {
    if (this != &src) {
        delete_tree(root);
        root = copy_tree(src.root);
    }
    return *this;
}

// Preorder: a node is copied before its children.
template<typename Key, typename Value>
Node<Key, Value>* TwoThreeTree<Key, Value>::copy_tree(
        const Node<Key, Value>* x) {
    if (x == nullptr) {
        return nullptr;
    }
    auto* t = new Node<Key, Value>();
    t->n = x->n;
    for (int i = 0; i < x->n; i++) {
        t->key[i] = x->key[i];
        t->value[i] = x->value[i];
    }
    for (int i = 0; i <= x->n; i++) {
        t->child[i] = copy_tree(x->child[i]);
    }
    return t;
}

template<typename Key, typename Value>
TwoThreeTree<Key, Value>::TwoThreeTree(
        TwoThreeTree&& src) noexcept {
    root = src.root;
    src.root = nullptr;
}

template<typename Key, typename Value>
TwoThreeTree<Key, Value>&
TwoThreeTree<Key, Value>::operator=(
        TwoThreeTree&& src) noexcept {
    if (this != &src) {
        delete_tree(root);
        root = src.root;
        src.root = nullptr;
    }
    return *this;
}

// ----------------------------------------------- search ----

// The number of keys in x that are smaller than key. If key
// is in x, it is key[i]; if not, it belongs in child[i].
template<typename Key, typename Value>
int TwoThreeTree<Key, Value>::position(
        const Node<Key, Value>* x, Key key) const {
    int i = 0;
    while (i < x->n && key > x->key[i]) {
        i++;
    }
    return i;
}

template<typename Key, typename Value>
Value TwoThreeTree<Key, Value>::get(Key key) const {
    Node<Key, Value>* x = root;
    while (x != nullptr) {
        int i = position(x, key);
        if (i < x->n && !(key < x->key[i])) {
            return x->value[i];    // the key is key[i]
        }
        x = x->child[i];
    }
    return Value{};    // the key is not in the tree
}

template<typename Key, typename Value>
bool TwoThreeTree<Key, Value>::contains(Key key) const {
    Node<Key, Value>* x = root;
    while (x != nullptr) {
        int i = position(x, key);
        if (i < x->n && !(key < x->key[i])) {
            return true;
        }
        x = x->child[i];
    }
    return false;
}

// --------------------------------- keys inside one node ----

// Puts key and value at position i of x, with the node right
// as the child to the right of the new key. The keys and
// children after position i move one place to the right.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::insert_key(
        Node<Key, Value>* x, int i, Key key, Value value,
        Node<Key, Value>* right) {
    for (int j = x->n; j > i; j--) {
        x->key[j] = x->key[j - 1];
        x->value[j] = x->value[j - 1];
        x->child[j + 1] = x->child[j];
    }
    x->key[i] = key;
    x->value[i] = value;
    x->child[i + 1] = right;
    x->n++;
}

// Removes key i of x and the child to its right. The keys and
// children after them move one place to the left.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::remove_key(
        Node<Key, Value>* x, int i) {
    for (int j = i; j < x->n - 1; j++) {
        x->key[j] = x->key[j + 1];
        x->value[j] = x->value[j + 1];
        x->child[j + 1] = x->child[j + 2];
    }
    x->n--;
    x->key[x->n] = Key{};
    x->value[x->n] = Value{};
    x->child[x->n + 1] = nullptr;
}

// ----------------------------------------------- insert ----

template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::put(Key key, Value value) {
    if (root == nullptr) {
        root = new Node<Key, Value>(key, value);
        return;
    }
    put(root, key, value);
    // A root that has become a 4-node is split under a new,
    // empty root. This is the only place where the tree grows
    // taller, and every path grows by one level at once.
    if (root->n == 3) {
        auto* t = new Node<Key, Value>();
        t->child[0] = root;
        root = t;
        split(root, 0);
    }
}

// Puts the key into the subtree rooted at x. Afterwards, x
// may be a temporary 4-node, which its caller splits.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::put(Node<Key, Value>* x,
                                   Key key, Value value) {
    int i = position(x, key);
    if (i < x->n && !(key < x->key[i])) {
        x->value[i] = value;    // the key is already here
    } else if (x->is_leaf()) {
        insert_key(x, i, key, value, nullptr);
    } else {
        put(x->child[i], key, value);
        if (x->child[i]->n == 3) {
            split(x, i);
        }
    }
}

// Splits child i of x, a temporary 4-node with the keys a, b
// and c, into a 2-node with a and a new 2-node with c, and
// moves b up into x, between the two.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::split(Node<Key, Value>* x,
                                     int i) {
    Node<Key, Value>* c = x->child[i];
    auto* right = new Node<Key, Value>(c->key[2],
                                       c->value[2]);
    right->child[0] = c->child[2];
    right->child[1] = c->child[3];
    insert_key(x, i, c->key[1], c->value[1], right);
    c->n = 1;
    c->key[1] = c->key[2] = Key{};
    c->value[1] = c->value[2] = Value{};
    c->child[2] = c->child[3] = nullptr;
}

// ----------------------------------------------- delete ----

template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::delete_any(Key key) {
    if (root == nullptr) {
        return;
    }
    delete_any(root, key);
    // A root that has lost its last key is replaced by its
    // only child. This is the only place where the tree gets
    // shorter, and it does so on every path at once.
    if (root->n == 0) {
        Node<Key, Value>* t = root;
        root = root->child[0];
        delete t;
    }
}

// Deletes the key from the subtree rooted at x. Afterwards,
// x may have no keys left, which its caller repairs.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::delete_any(
        Node<Key, Value>* x, Key key) {
    int i = position(x, key);
    bool here = i < x->n && !(key < x->key[i]);
    if (x->is_leaf()) {
        if (here) {
            remove_key(x, i);
        }
        return;    // if the key is not here, it is nowhere
    }
    if (here) {
        // Put the predecessor, the largest key of child i,
        // in its place. It is in a leaf, and it is the key
        // that we delete from child i instead.
        Node<Key, Value>* p = x->child[i];
        while (!p->is_leaf()) {
            p = p->child[p->n];
        }
        x->key[i] = p->key[p->n - 1];
        x->value[i] = p->value[p->n - 1];
        key = x->key[i];
    }
    delete_any(x->child[i], key);
    if (x->child[i]->n == 0) {
        fix(x, i);
    }
}

// Repairs child i of x, which has no keys left. It is merged
// with a neighbour and the key of x between the two. If the
// neighbour was a 3-node, the merged node is a temporary
// 4-node, and splitting it again moves one key of the
// neighbour across: that is borrowing.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::fix(Node<Key, Value>* x,
                                   int i) {
    int j;    // children j and j + 1 are merged
    if (i > 0 && x->child[i - 1]->n == 2) {
        j = i - 1;    // borrow from the left neighbour
    } else if (i < x->n && x->child[i + 1]->n == 2) {
        j = i;        // borrow from the right neighbour
    } else {
        j = (i > 0) ? i - 1 : i;    // merge with a 2-node
    }
    merge(x, j);
    if (x->child[j]->n == 3) {
        split(x, j);
    }
}

// Merges key j of x and child j + 1 into child j, and deletes
// the node that was child j + 1.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::merge(Node<Key, Value>* x,
                                     int j) {
    Node<Key, Value>* a = x->child[j];
    Node<Key, Value>* b = x->child[j + 1];
    insert_key(a, a->n, x->key[j], x->value[j], b->child[0]);
    for (int k = 0; k < b->n; k++) {
        insert_key(a, a->n, b->key[k], b->value[k],
                   b->child[k + 1]);
    }
    remove_key(x, j);
    delete b;
}

// ------------------------------ size, height and checks ----

template<typename Key, typename Value>
int TwoThreeTree<Key, Value>::size() const {
    return size(root);
}

template<typename Key, typename Value>
int TwoThreeTree<Key, Value>::size(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return 0;
    }
    int total = x->n;
    for (int i = 0; i <= x->n; i++) {
        total += size(x->child[i]);
    }
    return total;
}

template<typename Key, typename Value>
int TwoThreeTree<Key, Value>::node_count() const {
    return node_count(root);
}

template<typename Key, typename Value>
int TwoThreeTree<Key, Value>::node_count(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return 0;
    }
    int total = 1;
    for (int i = 0; i <= x->n; i++) {
        total += node_count(x->child[i]);
    }
    return total;
}

// Every leaf is at the same depth, so the height is the
// length of any path down, for example the leftmost one. An
// empty tree has height -1, as in Chapters 11 and 13.
template<typename Key, typename Value>
int TwoThreeTree<Key, Value>::height() const {
    int h = -1;
    for (Node<Key, Value>* x = root; x != nullptr;
         x = x->child[0]) {
        h++;
    }
    return h;
}

// Checks everything that makes a 2-3 tree: one or two keys in
// every node, in increasing order and between the keys of the
// ancestors (low and high, nullptr for no bound), a child for
// every gap between the keys of an internal node, and every
// leaf at the same depth.
template<typename Key, typename Value>
bool TwoThreeTree<Key, Value>::is_valid() const {
    int leaf_depth = -1;
    return root == nullptr ||
           is_valid(root, nullptr, nullptr, 0, leaf_depth);
}

template<typename Key, typename Value>
bool TwoThreeTree<Key, Value>::is_valid(
        const Node<Key, Value>* x, const Key* low,
        const Key* high, int depth, int& leaf_depth) const {
    if (x->n < 1 || x->n > 2) {
        return false;
    }
    for (int i = 0; i < x->n; i++) {
        if ((low != nullptr && !(*low < x->key[i])) ||
            (high != nullptr && !(x->key[i] < *high)) ||
            (i > 0 && !(x->key[i - 1] < x->key[i]))) {
            return false;
        }
    }
    for (int i = x->n + 1; i < 4; i++) {
        if (x->child[i] != nullptr) {
            return false;
        }
    }
    if (x->is_leaf()) {
        for (int i = 0; i <= x->n; i++) {
            if (x->child[i] != nullptr) {
                return false;
            }
        }
        if (leaf_depth == -1) {
            leaf_depth = depth;
        }
        return depth == leaf_depth;
    }
    for (int i = 0; i <= x->n; i++) {
        const Key* lo = (i == 0) ? low : &x->key[i - 1];
        const Key* hi = (i == x->n) ? high : &x->key[i];
        if (x->child[i] == nullptr ||
            !is_valid(x->child[i], lo, hi, depth + 1,
                      leaf_depth)) {
            return false;
        }
    }
    return true;
}

// --------------------------------------------- printing ----

template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::inorder() const {
    inorder(root);
}

// The keys of a node take turns with its children: child 0,
// key 0, child 1, key 1, and child 2 if there is one.
template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::inorder(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return;
    }
    for (int i = 0; i < x->n; i++) {
        inorder(x->child[i]);
        std::cout << x->key[i] << " ";
    }
    inorder(x->child[x->n]);
}

// The tree one level per line, each node in brackets, for
// example "[M]\n[E J] [R]\n".
template<typename Key, typename Value>
std::string TwoThreeTree<Key, Value>::levels() const {
    std::vector<std::string> out;
    levels(root, 0, out);
    std::string all;
    for (const std::string& line : out) {
        all += line + "\n";
    }
    return all;
}

template<typename Key, typename Value>
void TwoThreeTree<Key, Value>::levels(
        const Node<Key, Value>* x, int depth,
        std::vector<std::string>& out) const {
    if (x == nullptr) {
        return;
    }
    if (static_cast<int>(out.size()) == depth) {
        out.push_back("");
    }
    std::ostringstream node;
    node << "[";
    for (int i = 0; i < x->n; i++) {
        node << (i > 0 ? " " : "") << x->key[i];
    }
    node << "]";
    if (!out[depth].empty()) {
        out[depth] += " ";
    }
    out[depth] += node.str();
    for (int i = 0; i <= x->n; i++) {
        levels(x->child[i], depth + 1, out);
    }
}
