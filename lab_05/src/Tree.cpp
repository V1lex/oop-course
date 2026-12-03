#include "Tree.h"

#include <algorithm>
#include <utility>

Tree::Tree(Tree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

Tree& Tree::operator=(Tree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

bool Tree::insert(const Station& station) {
    auto* link = &root_;
    while (*link) {
        if (station < *(*link)->value) {
            link = &(*link)->left;
        } else if (*(*link)->value < station) {
            link = &(*link)->right;
        } else {
            return false;
        }
    }
    *link = std::make_unique<Node>(station);
    ++size_;
    return true;
}

std::weak_ptr<const Station> Tree::find(const Station& key) const noexcept {
    const Node* node = root_.get();
    while (node) {
        if (key < *node->value) {
            node = node->left.get();
        } else if (*node->value < key) {
            node = node->right.get();
        } else {
            return node->value;
        }
    }
    return {};
}

bool Tree::remove(const Station& key) {
    auto* p = &root_;
    while (*p && !(key == *(*p)->value)) {
        p = key < *(*p)->value ? &(*p)->left : &(*p)->right;
    }
    if (!*p) {
        return false;
    }
    if (!(*p)->left) {
        auto next = std::move((*p)->right);
        *p = std::move(next);
    } else if (!(*p)->right) {
        auto next = std::move((*p)->left);
        *p = std::move(next);
    } else {
        auto* min_right_link = &(*p)->right;
        while ((*min_right_link)->left) {
            min_right_link = &(*min_right_link)->left;
        }
        (*p)->value = std::move((*min_right_link)->value);
        auto next = std::move((*min_right_link)->right);
        *min_right_link = std::move(next);
    }
    --size_;
    return true;
}

std::size_t Tree::size() const noexcept {
    return size_;
}

std::size_t Tree::height() const noexcept {
    return height(root_.get());
}

std::size_t Tree::height(const Node* node) const noexcept {
    return node ? 1 + std::max(height(node->left.get()), height(node->right.get())) : 0;
}

void Tree::traverse(const Node* node, const Selector& selector, Selection& result, bool reverse) const {
    if (!node) {
        return;
    }
    traverse(reverse ? node->right.get() : node->left.get(), selector, result, reverse);
    if (selector.matches(*node->value)) {
        result.add(node->value);
    }
    traverse(reverse ? node->left.get() : node->right.get(), selector, result, reverse);
}

Selection Tree::select(const Selector& selector) const {
    Selection result;
    traverse(root_.get(), selector, result, false);
    return result;
}

Selection Tree::select_reverse(const Selector& selector) const {
    Selection result;
    traverse(root_.get(), selector, result, true);
    return result;
}
