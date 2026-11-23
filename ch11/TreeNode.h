#ifndef CH11_TREE_NODE_H
#define CH11_TREE_NODE_H

// One node of a binary tree: a key, two children,
// and nothing else. No size, no value and no rule
// about which key goes where; the binary search
// tree node of Chapter 13 adds all three.
template <typename Data>
struct TreeNode {
    Data key{};
    TreeNode* left{nullptr};    // no left child
    TreeNode* right{nullptr};   // no right child

    TreeNode() = default;
    explicit TreeNode(const Data& key) : key(key) {}
};

#endif
