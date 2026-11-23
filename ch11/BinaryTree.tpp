#pragma once

template<typename Data>
std::vector<Data>
BinaryTree::level_order(TreeNode<Data>* root) {
    std::vector<Data> keys;
    Queue<TreeNode<Data>*> queue;
    if (root != nullptr) {
        queue.enqueue(root);
    }

    while (!queue.is_empty()) {
        TreeNode<Data>* node = queue.dequeue();
        keys.push_back(node->key);
        if (node->left != nullptr) {
            queue.enqueue(node->left);
        }
        if (node->right != nullptr) {
            queue.enqueue(node->right);
        }
    }
    return keys;
}

// The node at position k gets the children at positions 2k and
// 2k + 1, exactly as in the array layout of a complete tree.
template<typename Data>
TreeNode<Data>* BinaryTree::from_array(const Data* arr, int len) {
    if (len < 1) {
        return nullptr;
    }
    std::vector<TreeNode<Data>*> node(len + 1, nullptr);
    for (int k = 1; k <= len; k++) {
        node[k] = new TreeNode<Data>(arr[k - 1]);
    }
    for (int k = 1; 2 * k <= len; k++) {
        node[k]->left = node[2 * k];
        if (2 * k + 1 <= len) {
            node[k]->right = node[2 * k + 1];
        }
    }
    return node[1];
}

// Level order again: a node's children go into the queue
// before the node itself is deleted.
template<typename Data>
void BinaryTree::destroy(TreeNode<Data>* root) {
    Queue<TreeNode<Data>*> queue;
    if (root != nullptr) {
        queue.enqueue(root);
    }
    while (!queue.is_empty()) {
        TreeNode<Data>* node = queue.dequeue();
        if (node->left != nullptr) {
            queue.enqueue(node->left);
        }
        if (node->right != nullptr) {
            queue.enqueue(node->right);
        }
        delete node;
    }
}
