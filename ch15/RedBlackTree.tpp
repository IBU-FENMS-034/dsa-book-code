// ------------------------------------------- searching ----

template<typename Key, typename Value>
Value RedBlackTree<Key, Value>::get(Key key) const {
    Node<Key, Value>* x = root;
    while (x != nullptr) {
        if (key < x->key) {
            x = x->left;
        } else if (key > x->key) {
            x = x->right;
        } else {
            return x->value;
        }
    }
    return Value{};    // the key is not in the tree
}

template<typename Key, typename Value>
bool RedBlackTree<Key, Value>::contains(Key key) const {
    Node<Key, Value>* x = root;
    while (x != nullptr) {
        if (key < x->key) {
            x = x->left;
        } else if (key > x->key) {
            x = x->right;
        } else {
            return true;
        }
    }
    return false;
}

template<typename Key, typename Value>
Key RedBlackTree<Key, Value>::find_min() const {
    if (root == nullptr) {
        throw std::out_of_range("RedBlackTree is empty");
    }
    return find_min(root)->key;
}

template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::find_min(
        Node<Key, Value>* x) const {
    if (x->left == nullptr) {
        return x;
    }
    return find_min(x->left);
}

// -------------------------- rotations and colour flips ----

// A null link counts as black.
template<typename Key, typename Value>
bool RedBlackTree<Key, Value>::is_red(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return false;
    }
    return x->color == RED;
}

// Turns the red link from h to its right child x into a red
// link from x to its left child h, and returns x.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::rotate_left(
        Node<Key, Value>* h) {
    Node<Key, Value>* x = h->right;
    h->right = x->left;
    x->left = h;
    x->color = h->color;
    h->color = RED;
    x->size = h->size;
    h->size = 1 + size(h->left) + size(h->right);
    return x;
}

// The mirror image: the red link from h to its left child x
// becomes a red link from x to its right child h.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::rotate_right(
        Node<Key, Value>* h) {
    Node<Key, Value>* x = h->left;
    h->left = x->right;
    x->right = h;
    x->color = h->color;
    h->color = RED;
    x->size = h->size;
    h->size = 1 + size(h->left) + size(h->right);
    return x;
}

// Inverts the colours of h and both its children. In put, it
// splits a temporary 4-node; in the deletions, it joins two
// 2-nodes and a key of their parent into one.
template<typename Key, typename Value>
void RedBlackTree<Key, Value>::flip_colors(
        Node<Key, Value>* h) {
    h->color = !h->color;
    h->left->color = !h->left->color;
    h->right->color = !h->right->color;
}

// ------------------------------------------- insertion ----

template<typename Key, typename Value>
void RedBlackTree<Key, Value>::put(Key key, Value value) {
    root = put(root, key, value);
    root->color = BLACK;
}

template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::put(
        Node<Key, Value>* x, Key key, Value value) {
    if (x == nullptr) {
        return new Node<Key, Value>(key, value, RED);
    }

    if (key < x->key) {
        x->left = put(x->left, key, value);
    } else if (key > x->key) {
        x->right = put(x->right, key, value);
    } else {
        x->value = value;
    }

    // Colour balancing, on the way back up
    if (is_red(x->right) && !is_red(x->left)) {
        x = rotate_left(x);
    }
    if (is_red(x->left) && is_red(x->left->left)) {
        x = rotate_right(x);
    }
    if (is_red(x->left) && is_red(x->right)) {
        flip_colors(x);
    }

    x->size = 1 + size(x->left) + size(x->right);
    return x;
}

// -------------------------------------------- deletion ----

// The three checks of put, applied on the way back up after a
// deletion.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::fix_up(
        Node<Key, Value>* h) {
    if (is_red(h->right) && !is_red(h->left)) {
        h = rotate_left(h);
    }
    if (is_red(h->left) && is_red(h->left->left)) {
        h = rotate_right(h);
    }
    if (is_red(h->left) && is_red(h->right)) {
        flip_colors(h);
    }

    h->size = 1 + size(h->left) + size(h->right);
    return h;
}

// h is red, or it is the root, and both its children are
// black. Makes h->left or one of its children red, by merging
// with the right sibling or, if the sibling is a 3-node, by
// borrowing a key from it.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::move_red_left(
        Node<Key, Value>* h) {
    flip_colors(h);
    if (is_red(h->right->left)) {
        h->right = rotate_right(h->right);
        h = rotate_left(h);
        flip_colors(h);
    }
    return h;
}

// The mirror image, which makes h->right or one of its
// children red.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::move_red_right(
        Node<Key, Value>* h) {
    flip_colors(h);
    if (is_red(h->left->left)) {
        h = rotate_right(h);
        flip_colors(h);
    }
    return h;
}

template<typename Key, typename Value>
void RedBlackTree<Key, Value>::delete_min() {
    if (root == nullptr) {
        throw std::out_of_range("RedBlackTree is empty");
    }
    root = delete_min(root);
    if (root != nullptr) {
        root->color = BLACK;
    }
}

template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::delete_min(
        Node<Key, Value>* h) {
    if (h->left == nullptr) {
        delete h;
        return nullptr;
    }

    if (!is_red(h->left) && !is_red(h->left->left)) {
        h = move_red_left(h);
    }

    h->left = delete_min(h->left);
    return fix_up(h);
}

template<typename Key, typename Value>
void RedBlackTree<Key, Value>::delete_any(Key key) {
    if (!contains(key)) {
        return;
    }
    root = delete_any(root, key);
    if (root != nullptr) {
        root->color = BLACK;
    }
}

// key is somewhere in the subtree of h.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::delete_any(
        Node<Key, Value>* h, Key key) {
    if (key < h->key) {
        if (!is_red(h->left) && !is_red(h->left->left)) {
            h = move_red_left(h);
        }
        h->left = delete_any(h->left, key);
    } else {
        if (is_red(h->left)) {
            h = rotate_right(h);
        }
        if (key == h->key && h->right == nullptr) {
            delete h;
            return nullptr;
        }
        if (!is_red(h->right) && !is_red(h->right->left)) {
            h = move_red_right(h);
        }
        if (key == h->key) {
            // Replace h by its successor, the minimum of its
            // right subtree, and delete the successor there.
            Node<Key, Value>* min = find_min(h->right);
            h->key = min->key;
            h->value = min->value;
            h->right = delete_min(h->right);
        } else {
            h->right = delete_any(h->right, key);
        }
    }
    return fix_up(h);
}

// ------------------------------------- size and height ----

template<typename Key, typename Value>
int RedBlackTree<Key, Value>::size() const {
    return size(root);
}

template<typename Key, typename Value>
int RedBlackTree<Key, Value>::size(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return 0;
    }
    return x->size;
}

template<typename Key, typename Value>
int RedBlackTree<Key, Value>::height() const {
    return height(root);
}

template<typename Key, typename Value>
int RedBlackTree<Key, Value>::height(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return -1;
    }
    int l = height(x->left);
    int r = height(x->right);
    return 1 + (l > r ? l : r);
}

template<typename Key, typename Value>
int RedBlackTree<Key, Value>::red_count() const {
    return red_count(root);
}

template<typename Key, typename Value>
int RedBlackTree<Key, Value>::red_count(
        const Node<Key, Value>* x) const {
    if (x == nullptr) {
        return 0;
    }
    return (is_red(x) ? 1 : 0) + red_count(x->left)
           + red_count(x->right);
}

// -------------------------------------------- checking ----

// Checks every rule of a left-leaning red-black tree: keys in
// symmetric order, correct sizes, a black root, no red right
// links, no red node with a red child, and the same number of
// black links on every path from the root to a null link.
template<typename Key, typename Value>
bool RedBlackTree<Key, Value>::is_valid() const {
    if (is_red(root)) {
        return false;
    }
    int path_blacks = -1;
    return is_valid(root, nullptr, nullptr, 0, path_blacks);
}

template<typename Key, typename Value>
bool RedBlackTree<Key, Value>::is_valid(
        const Node<Key, Value>* x, const Key* low,
        const Key* high, int blacks, int& path_blacks) const {
    if (x == nullptr) {
        // The first null link we meet sets the count that
        // every other one has to match.
        if (path_blacks < 0) {
            path_blacks = blacks;
        }
        return blacks == path_blacks;
    }
    if (low != nullptr && !(*low < x->key)) {
        return false;
    }
    if (high != nullptr && !(x->key < *high)) {
        return false;
    }
    if (x->size != 1 + size(x->left) + size(x->right)) {
        return false;
    }
    if (is_red(x->right)) {
        return false;
    }
    if (is_red(x) && is_red(x->left)) {
        return false;
    }
    if (!is_red(x)) {
        blacks++;
    }
    return is_valid(x->left, low, &x->key, blacks,
                    path_blacks)
        && is_valid(x->right, &x->key, high, blacks,
                    path_blacks);
}

// The 2-3 tree that this tree stands for, one level per line,
// in the format of Chapter 14: "[M]\n[E J] [R]\n". A black
// node and its red left child, if any, are one 2-3 node.
template<typename Key, typename Value>
std::string RedBlackTree<Key, Value>::levels() const {
    std::vector<std::string> out;
    levels(root, 0, out);
    std::string s;
    for (const std::string& line : out) {
        s += line + "\n";
    }
    return s;
}

template<typename Key, typename Value>
void RedBlackTree<Key, Value>::levels(
        const Node<Key, Value>* x, int depth,
        std::vector<std::string>& out) const {
    if (x == nullptr) {
        return;
    }
    if (static_cast<int>(out.size()) <= depth) {
        out.push_back("");
    }
    std::string& line = out[depth];
    if (!line.empty()) {
        line += " ";
    }
    const Node<Key, Value>* a = nullptr;    // the smaller key
    if (is_red(x->left)) {
        a = x->left;
    }
    std::ostringstream keys;
    keys << "[";
    if (a != nullptr) {
        keys << a->key << " ";
    }
    keys << x->key << "]";
    line += keys.str();
    if (a != nullptr) {
        levels(a->left, depth + 1, out);
        levels(a->right, depth + 1, out);
    } else {
        levels(x->left, depth + 1, out);
    }
    levels(x->right, depth + 1, out);
}

// ---------------------------------------- Rule of Five ----

template<typename Key, typename Value>
RedBlackTree<Key, Value>::RedBlackTree(
        std::initializer_list<std::pair<Key, Value>> list) {
    for (const auto& kv : list) {
        put(kv.first, kv.second);
    }
}

template<typename Key, typename Value>
RedBlackTree<Key, Value>::RedBlackTree(
        const RedBlackTree& src) {
    root = copy_tree(src.root);
}

template<typename Key, typename Value>
RedBlackTree<Key, Value>& RedBlackTree<Key, Value>::operator=(
        const RedBlackTree& src) {
    if (this != &src) {
        delete_tree(root);
        root = copy_tree(src.root);
    }
    return *this;
}

template<typename Key, typename Value>
RedBlackTree<Key, Value>::RedBlackTree(
        RedBlackTree&& src) noexcept {
    root = src.root;
    src.root = nullptr;
}

template<typename Key, typename Value>
RedBlackTree<Key, Value>& RedBlackTree<Key, Value>::operator=(
        RedBlackTree&& src) noexcept {
    if (this != &src) {
        delete_tree(root);
        root = src.root;
        src.root = nullptr;
    }
    return *this;
}

template<typename Key, typename Value>
RedBlackTree<Key, Value>::~RedBlackTree() {
    delete_tree(root);
}

template<typename Key, typename Value>
void RedBlackTree<Key, Value>::delete_tree(
        Node<Key, Value>* x) {
    if (x != nullptr) {
        delete_tree(x->left);
        delete_tree(x->right);
        delete x;
    }
}

// Copies the colour with the key, the value and the size.
template<typename Key, typename Value>
Node<Key, Value>* RedBlackTree<Key, Value>::copy_tree(
        const Node<Key, Value>* x) {
    if (x == nullptr) {
        return nullptr;
    }
    Node<Key, Value>* t =
        new Node<Key, Value>(x->key, x->value, x->color);
    t->left = copy_tree(x->left);
    t->right = copy_tree(x->right);
    t->size = x->size;
    return t;
}
