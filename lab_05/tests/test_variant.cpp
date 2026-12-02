#include <gtest/gtest.h>

#include "Tree.h"

#include <stdexcept>
#include <utility>

TEST(TreeTest, InsertsAndRejectsDuplicate) {
    Station first("А", "1", 5);
    Station same_key("Б", "2", 5);
    Station larger("В", "1", 6);
    EXPECT_TRUE(first == same_key);
    EXPECT_FALSE(first < same_key);
    EXPECT_TRUE(first < larger);

    Tree tree;
    EXPECT_TRUE(tree.insert(Station("А", "1", 5)));
    EXPECT_FALSE(tree.insert(Station("Б", "2", 5)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.remove(Station("", "", 6)));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(TreeTest, FindsStoredRecordUsingKeyOnly) {
    Tree tree;
    tree.insert(Station("А", "1", 5));
    auto station = tree.find(Station("", "", 5)).lock();
    ASSERT_TRUE(station);
    EXPECT_EQ(station->name(), "А");
    EXPECT_TRUE(tree.find(Station("", "", 1)).expired());
}

TEST(TreeTest, HeightAndMove) {
    Tree tree;
    EXPECT_EQ(tree.height(), 0u);
    tree.insert(Station("", "", 3));
    EXPECT_EQ(tree.height(), 1u);
    tree.insert(Station("", "", 2));
    tree.insert(Station("", "", 1));
    EXPECT_EQ(tree.height(), 3u);

    Tree moved = std::move(tree);
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(moved.size(), 3u);
}

TEST(TreeTest, InOrderAndReverseOrder) {
    Tree tree;
    for (std::size_t flow : {3u, 1u, 4u, 2u}) {
        tree.insert(Station("", "", flow));
    }
    AllSelector all;
    auto ascending = tree.select(all);
    auto descending = tree.select_reverse(all);
    ASSERT_EQ(ascending.size(), 4u);
    ASSERT_EQ(descending.size(), 4u);
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(ascending[i].lock()->flow(), i + 1);
        EXPECT_EQ(descending[i].lock()->flow(), 4 - i);
    }
}

TEST(TreeTest, RemovesLeafAndKeepsOrder) {
    Tree tree;
    for (std::size_t flow : {3u, 1u, 4u, 2u}) {
        tree.insert(Station("", "", flow));
    }
    EXPECT_TRUE(tree.remove(Station("", "", 2)));
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_TRUE(tree.find(Station("", "", 2)).expired());
    AllSelector all;
    auto selection = tree.select(all);
    ASSERT_EQ(selection.size(), 3u);
    EXPECT_EQ(selection[0].lock()->flow(), 1);
    EXPECT_EQ(selection[1].lock()->flow(), 3);
    EXPECT_EQ(selection[2].lock()->flow(), 4);
}

TEST(TreeTest, RemovesNodeWithOneChild) {
    Tree tree;
    for (std::size_t flow : {3u, 1u, 4u, 2u}) {
        tree.insert(Station("", "", flow));
    }
    EXPECT_TRUE(tree.remove(Station("", "", 1)));
    EXPECT_EQ(tree.size(), 3u);
    AllSelector all;
    auto selection = tree.select(all);
    ASSERT_EQ(selection.size(), 3u);
    EXPECT_EQ(selection[0].lock()->flow(), 2);
    EXPECT_EQ(selection[1].lock()->flow(), 3);
    EXPECT_EQ(selection[2].lock()->flow(), 4);
}

TEST(TreeTest, RemovesNodeWithTwoChildrenAndPreservesSuccessor) {
    Tree tree;
    for (std::size_t flow : {4u, 2u, 7u, 5u, 6u, 8u}) {
        tree.insert(Station("", "", flow));
    }
    auto old = tree.find(Station("", "", 4));
    auto successor = tree.find(Station("", "", 5));
    EXPECT_TRUE(tree.remove(Station("", "", 4)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_TRUE(old.expired());
    EXPECT_FALSE(successor.expired());
    AllSelector all;
    auto selection = tree.select(all);
    ASSERT_EQ(selection.size(), 5u);
    const std::size_t expected[] = {2, 5, 6, 7, 8};
    for (std::size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(selection[i].lock()->flow(), expected[i]);
    }
}

TEST(SelectionTest, LineCriterionAndOrder) {
    Tree tree;
    tree.insert(Station("А", "1", 4));
    tree.insert(Station("Б", "2", 1));
    tree.insert(Station("В", "1", 3));
    tree.insert(Station("Г", "1", 2));
    LineSelector selector("1");
    auto selection = tree.select(selector);
    ASSERT_EQ(selection.size(), 3u);
    EXPECT_EQ(selection[0].lock()->flow(), 2);
    EXPECT_EQ(selection[1].lock()->flow(), 3);
    EXPECT_EQ(selection[2].lock()->flow(), 4);
}

TEST(SelectionTest, EmptySelection) {
    Tree tree;
    AllSelector all;
    auto empty_tree = tree.select(all);
    EXPECT_TRUE(empty_tree.empty());

    tree.insert(Station("А", "1", 1));
    LineSelector selector("2");
    auto selection = tree.select(selector);
    EXPECT_TRUE(selection.empty());
}

TEST(SelectionTest, DifferentCriteriaAndTreeUnchanged) {
    Tree tree;
    tree.insert(Station("А", "1", 3));
    tree.insert(Station("Б", "2", 1));
    tree.insert(Station("В", "2", 2));
    AllSelector all;
    LineSelector selector("1");
    auto all_before = tree.select(all);
    auto selected = tree.select(selector);
    EXPECT_EQ(all_before.size(), 3u);
    EXPECT_EQ(selected.size(), 1u);
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(tree.height(), 3u);
    auto all_after = tree.select(all);
    for (std::size_t i = 0; i < all_before.size(); ++i) {
        EXPECT_EQ(all_before[i].lock(), all_after[i].lock());
    }
}

TEST(SelectionTest, CopiesAndExpiresIndependently) {
    Tree tree;
    tree.insert(Station("А", "1", 1));
    AllSelector all;
    auto selection = tree.select(all);
    auto copy = selection;
    selection.add(selection[0]);
    ASSERT_EQ(copy.size(), 1u);
    EXPECT_TRUE(tree.remove(Station("", "", 1)));
    EXPECT_EQ(selection.size(), 2u);
    EXPECT_EQ(copy.size(), 1u);
    EXPECT_TRUE(selection[0].expired());
    EXPECT_TRUE(copy[0].expired());
}

TEST(SelectionTest, MovesAndEmptiesSource) {
    Tree tree;
    tree.insert(Station("А", "1", 1));
    AllSelector all;
    auto selection = tree.select(all);
    auto moved = std::move(selection);
    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(moved.size(), 1u);
    EXPECT_FALSE(moved[0].expired());
}

TEST(SelectionTest, GrowsGeometricallyAndChecksBounds) {
    Tree tree;
    for (std::size_t i = 0; i < 5; ++i) {
        tree.insert(Station("А", "1", i));
    }
    AllSelector all;
    auto selection = tree.select(all);
    EXPECT_EQ(selection.capacity(), 8u);
    EXPECT_THROW(selection[5], std::out_of_range);
}

TEST(TreeTest, LiveCountAfterRemovalAndDestruction) {
    EXPECT_EQ(Station::live_count(), 0u);
    {
        Tree tree;
        tree.insert(Station("А", "1", 1));
        tree.insert(Station("Б", "2", 2));
        EXPECT_EQ(Station::live_count(), 2u);
        {
            Station key("", "", 1);
            EXPECT_TRUE(tree.remove(key));
        }
        EXPECT_EQ(Station::live_count(), 1u);
    }
    EXPECT_EQ(Station::live_count(), 0u);
}
