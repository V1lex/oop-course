#pragma once

#include "Selection.h"
#include "Selector.h"

#include <cstddef>
#include <memory>

class Tree {
public:
    Tree() = default;
    ~Tree() = default;
    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;
    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;

    bool insert(const Station& station);
    bool remove(const Station& key);
    std::weak_ptr<const Station> find(const Station& key) const noexcept;

    std::size_t size() const noexcept;
    std::size_t height() const noexcept;

    Selection select(const Selector& selector) const;
    Selection select_reverse(const Selector& selector) const;

private:
    struct Node {
        Node(const Station& station) : value(std::make_shared<Station>(station)) {}

        std::shared_ptr<const Station> value;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    std::size_t height(const Node* node) const noexcept;
    void traverse(const Node* node, const Selector& selector, Selection& result, bool reverse) const;
};
