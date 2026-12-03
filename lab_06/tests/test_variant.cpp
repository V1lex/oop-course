#include <gtest/gtest.h>

#include "Campus.h"

class TestRoom : public Room {
public:
    TestRoom(int id, const Dormitory& dormitory, int floor, int number) : Room(id, dormitory, floor, number) {}

    std::string type() const override {
        return "Тестовая";
    }

    long long price() const override {
        return static_cast<long long>(base_price()) * 3;
    }
};

std::unique_ptr<Room> create_test_room(int id, const Dormitory& dormitory, int floor, int number) {
    return std::make_unique<TestRoom>(id, dormitory, floor, number);
}

class PriceCriterion : public RoomCriterion {
public:
    std::string name() const override {
        return "Цена";
    }

    bool matches(const Room& room, int value) const override {
        return room.price() == value;
    }
};

TEST(CampusTest, AddsAndFindsDormitory) {
    Campus campus;
    EXPECT_TRUE(campus.commands().add_dormitory(1, "Первое", 1000));
    EXPECT_FALSE(campus.commands().add_dormitory(1, "Другое", 1000));
    ASSERT_NE(campus.queries().find_dormitory(1), nullptr);
    EXPECT_EQ(campus.queries().find_dormitory(1)->name, "Первое");
}

TEST(CampusTest, UpdatesAndRemovesDormitory) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    EXPECT_TRUE(campus.commands().update_dormitory(1, "Новое", 1000));
    EXPECT_EQ(campus.queries().find_dormitory(1)->name, "Новое");
    EXPECT_TRUE(campus.commands().remove_dormitory(1));
    EXPECT_EQ(campus.queries().find_dormitory(1), nullptr);
}

TEST(CampusTest, AddsThreeRoomTypes) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    EXPECT_TRUE(campus.commands().add_room("Стандартная", 1, 1, 1, 100));
    EXPECT_TRUE(campus.commands().add_room("Улучшенная", 2, 1, 2, 200));
    EXPECT_TRUE(campus.commands().add_room("Люкс", 3, 1, 3, 300));
    EXPECT_EQ(campus.queries().find_room(1)->price(), 1000);
    EXPECT_EQ(campus.queries().find_room(2)->price(), 2000);
    EXPECT_EQ(campus.queries().find_room(3)->price(), 3000);
    campus.register_room_type("Тестовая", create_test_room);
    EXPECT_TRUE(campus.commands().add_room("Тестовая", 4, 1, 4, 400));
    EXPECT_EQ(campus.queries().find_room(4)->price(), 3000);
    EXPECT_TRUE(campus.commands().update_dormitory(1, "Первое", 1500));
    EXPECT_EQ(campus.queries().find_room(1)->price(), 1500);
    EXPECT_EQ(campus.queries().find_room(2)->price(), 3000);
}

TEST(CampusTest, RejectsInvalidRooms) {
    Campus campus;
    EXPECT_FALSE(campus.commands().add_room("Стандартная", 1, 9, 1, 1));
    campus.commands().add_dormitory(1, "Первое", 1000);
    EXPECT_FALSE(campus.commands().add_room("Неизвестная", 1, 1, 1, 1));
    EXPECT_FALSE(campus.commands().add_room("Люкс", 1, 1, 0, 1));
}

TEST(CampusTest, UpdatesAndRemovesRoom) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    EXPECT_TRUE(campus.commands().update_room("Люкс", 1, 1, 2, 200));
    EXPECT_EQ(campus.queries().find_room(1)->price(), 3000);
    EXPECT_TRUE(campus.commands().remove_room(1));
    EXPECT_EQ(campus.queries().find_room(1), nullptr);
}

TEST(CampusTest, AddsAndFindsStudent) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    EXPECT_FALSE(campus.commands().add_student(1, "Анна", 2));
    EXPECT_TRUE(campus.commands().add_student(1, "Анна", 1));
    ASSERT_NE(campus.queries().find_student(1), nullptr);
    EXPECT_EQ(campus.queries().find_student(1)->name, "Анна");
}

TEST(CampusTest, UpdatesAndRemovesStudent) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    campus.commands().add_student(1, "Анна", 1);
    EXPECT_TRUE(campus.commands().update_student(1, "Мария", 1));
    EXPECT_EQ(campus.queries().find_student(1)->name, "Мария");
    EXPECT_TRUE(campus.commands().remove_student(1));
    EXPECT_EQ(campus.queries().find_student(1), nullptr);
}

TEST(CampusTest, ProtectsReferencedRecords) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    campus.commands().add_student(1, "Анна", 1);
    EXPECT_FALSE(campus.commands().remove_dormitory(1));
    EXPECT_FALSE(campus.commands().remove_room(1));
}

TEST(CampusTest, SearchesByFloor) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    campus.commands().add_room("Люкс", 2, 1, 2, 200);
    FloorCriterion criterion;
    auto rooms = campus.queries().select(criterion, 2);
    ASSERT_EQ(rooms.size(), 1u);
    EXPECT_EQ(rooms[0]->id(), 2);
}

TEST(CampusTest, SearchesByDormitory) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_dormitory(2, "Второе", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    campus.commands().add_room("Люкс", 2, 2, 2, 200);
    DormitoryCriterion criterion;
    EXPECT_EQ(campus.queries().select(criterion, 2).size(), 1u);
    EXPECT_EQ(campus.queries().select(criterion, 3).size(), 0u);
    campus.register_criterion(std::make_unique<PriceCriterion>());
    EXPECT_EQ(campus.queries().select(*campus.criteria().back(), 3000).size(), 1u);
}

TEST(CampusTest, CountsAndSumsByCriterion) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    campus.commands().add_room("Люкс", 2, 1, 1, 101);
    FloorCriterion criterion;
    EXPECT_EQ(campus.queries().count(criterion, 1), 2u);
    EXPECT_EQ(campus.queries().total_price(criterion, 1), 4000);
}

TEST(CampusTest, TopAndConditionalRemoval) {
    Campus campus;
    campus.commands().add_dormitory(1, "Первое", 1000);
    campus.commands().add_room("Стандартная", 1, 1, 1, 100);
    campus.commands().add_room("Люкс", 2, 1, 1, 101);
    campus.commands().add_student(1, "Анна", 1);
    auto top = campus.queries().top_rooms(1);
    ASSERT_EQ(top.size(), 1u);
    EXPECT_EQ(top[0]->id(), 2);
    FloorCriterion criterion;
    EXPECT_EQ(campus.commands().remove_matching(criterion, 1), 1u);
    EXPECT_NE(campus.queries().find_room(1), nullptr);
    EXPECT_EQ(campus.queries().find_room(2), nullptr);
}
