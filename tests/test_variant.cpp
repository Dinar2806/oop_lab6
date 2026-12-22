#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include "campus_commands.h"
#include "map_repository.h"
#include "room_criterion.h"
#include "room_queries.h"

class CampusTest : public testing::Test
{
protected:
    MapRepository<Student> students;
    MapRepository<Room> rooms;
    MapRepository<Dormitory> dormitories;
    CampusCommands commands{students, rooms, dormitories};
    RoomQueries queries{rooms};

    void SetUp() override
    {
        commands.addDormitory(Dormitory(1, "Общежитие 1", "ул. Лесная, 1"));
        commands.addDormitory(Dormitory(2, "Общежитие 2", "ул. Лесная, 2"));
        commands.addRoom(std::make_shared<StandardRoom>(1, 1, 101, 1));
        commands.addRoom(std::make_shared<ImprovedRoom>(2, 1, 201, 2));
        commands.addRoom(std::make_shared<LuxuryRoom>(3, 2, 201, 2));
        commands.addRoom(std::make_shared<StandardRoom>(4, 2, 103, 1));
    }
};

TEST(RoomTest, RoomTypesHaveDifferentBehavior) {
    StandardRoom standard(1, 1, 101, 1);
    ImprovedRoom improved(2, 1, 102, 1);
    LuxuryRoom luxury(3, 1, 103, 1);

    const Room& room = standard;
    EXPECT_EQ(room.capacity(), 4);
    EXPECT_DOUBLE_EQ(room.monthlyPrice(), 1000.0);
    EXPECT_EQ(improved.capacity(), 2);
    EXPECT_DOUBLE_EQ(improved.monthlyPrice(), 2000.0);
    EXPECT_EQ(luxury.capacity(), 1);
    EXPECT_DOUBLE_EQ(luxury.monthlyPrice(), 3500.0);
    EXPECT_NE(standard.type(), improved.type());
    EXPECT_NE(improved.type(), luxury.type());
}

TEST(RoomTest, InvalidFields) {
    EXPECT_THROW(StandardRoom(0, 1, 101, 1), std::invalid_argument);
    EXPECT_THROW(StandardRoom(1, 0, 101, 1), std::invalid_argument);
    EXPECT_THROW(ImprovedRoom(1, 1, -1, 1), std::invalid_argument);
    EXPECT_THROW(LuxuryRoom(1, 1, 101, 0), std::invalid_argument);
    EXPECT_THROW(Student(0, "Иванов", 0), std::invalid_argument);
    EXPECT_THROW(Student(1, "", 0), std::invalid_argument);
    EXPECT_THROW(Student(1, "Иванов", -1), std::invalid_argument);
    EXPECT_THROW(Dormitory(1, "", "Адрес"), std::invalid_argument);
    EXPECT_THROW(Dormitory(1, "Общежитие", ""), std::invalid_argument);
    EXPECT_THROW(FloorCriterion(0), std::invalid_argument);
    EXPECT_THROW(DormitoryCriterion(-1), std::invalid_argument);
}

TEST(RoomTest, StreamOutput) {
    std::ostringstream os;
    os << LuxuryRoom(1, 2, 301, 3);
    EXPECT_NE(os.str().find("Люкс"), std::string::npos);
    EXPECT_NE(os.str().find("Общежитие: 2"), std::string::npos);
    EXPECT_NE(os.str().find("Этаж: 3"), std::string::npos);
    EXPECT_NE(os.str().find("3500"), std::string::npos);
}

TEST(RepositoryTest, InsertFindUpdateRemove) {
    MapRepository<Student> students;
    EXPECT_TRUE(students.insert(std::make_shared<const Student>(1, "Иванов", 0)));
    EXPECT_FALSE(students.insert(std::make_shared<const Student>(1, "Петров", 0)));
    ASSERT_NE(students.find(1), nullptr);
    EXPECT_EQ(students.find(1)->name(), "Иванов");
    EXPECT_EQ(students.find(2), nullptr);

    EXPECT_TRUE(students.update(std::make_shared<const Student>(1, "Сидоров", 0)));
    EXPECT_FALSE(students.update(std::make_shared<const Student>(2, "Петров", 0)));
    ASSERT_NE(students.find(1), nullptr);
    EXPECT_EQ(students.find(1)->name(), "Сидоров");
    EXPECT_TRUE(students.remove(1));
    EXPECT_FALSE(students.remove(1));
    EXPECT_EQ(students.find(1), nullptr);
}

TEST(RepositoryTest, TableOrderAndEmptyRecords) {
    MapRepository<Dormitory> dormitories;
    EXPECT_THROW(dormitories.insert(nullptr), std::invalid_argument);
    EXPECT_THROW(dormitories.update(nullptr), std::invalid_argument);
    dormitories.insert(std::make_shared<const Dormitory>(5, "Общежитие 5", "Адрес 5"));
    dormitories.insert(std::make_shared<const Dormitory>(2, "Общежитие 2", "Адрес 2"));
    auto records = dormitories.all();
    ASSERT_EQ(records.size(), 2u);
    EXPECT_EQ(records[0]->id(), 2);
    EXPECT_EQ(records[1]->id(), 5);
}

TEST_F(CampusTest, DormitoryCrud) {
    EXPECT_TRUE(commands.addDormitory(Dormitory(3, "Общежитие 3", "Адрес 3")));
    EXPECT_FALSE(commands.addDormitory(Dormitory(3, "Дубликат", "Адрес")));
    EXPECT_TRUE(commands.updateDormitory(Dormitory(3, "Новое название", "Новый адрес")));
    EXPECT_FALSE(commands.updateDormitory(Dormitory(5, "Общежитие", "Адрес")));
    ASSERT_NE(dormitories.find(3), nullptr);
    EXPECT_EQ(dormitories.find(3)->address(), "Новый адрес");
    EXPECT_TRUE(commands.removeDormitory(3));
    EXPECT_FALSE(commands.removeDormitory(3));
}

TEST_F(CampusTest, RoomCrudAndChangeType) {
    EXPECT_TRUE(commands.addRoom(std::make_shared<StandardRoom>(5, 1, 302, 3)));
    EXPECT_FALSE(commands.addRoom(std::make_shared<LuxuryRoom>(5, 1, 303, 3)));
    EXPECT_TRUE(commands.updateRoom(std::make_shared<LuxuryRoom>(5, 2, 302, 3)));
    EXPECT_FALSE(commands.updateRoom(std::make_shared<LuxuryRoom>(6, 2, 303, 3)));
    auto room = rooms.find(5);
    ASSERT_NE(room, nullptr);
    EXPECT_EQ(room->dormitoryId(), 2);
    EXPECT_EQ(room->capacity(), 1);
    EXPECT_DOUBLE_EQ(room->monthlyPrice(), 3500.0);
    EXPECT_TRUE(commands.removeRoom(5));
    EXPECT_FALSE(commands.removeRoom(5));
}

TEST_F(CampusTest, RoomRequiresExistingDormitoryAndUniqueNumber) {
    EXPECT_THROW(commands.addRoom(std::make_shared<StandardRoom>(5, 99, 301, 3)),
                 std::invalid_argument);
    EXPECT_THROW(commands.addRoom(std::make_shared<StandardRoom>(5, 1, 101, 1)),
                 std::invalid_argument);
    EXPECT_THROW(commands.updateRoom(std::make_shared<StandardRoom>(2, 1, 101, 1)),
                 std::invalid_argument);
    EXPECT_EQ(rooms.find(5), nullptr);
    ASSERT_NE(rooms.find(2), nullptr);
    EXPECT_EQ(rooms.find(2)->number(), 201);
    EXPECT_TRUE(commands.addRoom(std::make_shared<StandardRoom>(5, 2, 101, 1)));
}

TEST_F(CampusTest, StudentCrudAndResettlement) {
    EXPECT_TRUE(commands.addStudent(Student(1, "Иванов", 1)));
    EXPECT_FALSE(commands.addStudent(Student(1, "Петров", 2)));
    EXPECT_TRUE(commands.updateStudent(Student(1, "Иванов", 2)));
    EXPECT_FALSE(commands.updateStudent(Student(2, "Сидоров", 2)));
    ASSERT_NE(students.find(1), nullptr);
    EXPECT_EQ(students.find(1)->roomId(), 2);
    EXPECT_TRUE(commands.updateStudent(Student(1, "Иванов", 0)));
    EXPECT_EQ(students.find(1)->roomId(), 0);
    EXPECT_TRUE(commands.removeStudent(1));
    EXPECT_FALSE(commands.removeStudent(1));
}

TEST_F(CampusTest, StudentRequiresExistingRoom) {
    EXPECT_THROW(commands.addStudent(Student(1, "Иванов", 99)), std::invalid_argument);
    EXPECT_EQ(students.find(1), nullptr);
    EXPECT_TRUE(commands.addStudent(Student(1, "Иванов", 0)));
    EXPECT_THROW(commands.updateStudent(Student(1, "Иванов", 99)), std::invalid_argument);
    EXPECT_EQ(students.find(1)->roomId(), 0);
}

TEST_F(CampusTest, DifferentRoomCapacitiesLimitSettlement) {
    for (int id = 1; id <= 4; id++)
    {
        EXPECT_TRUE(commands.addStudent(Student(id, "Студент", 1)));
    }
    EXPECT_THROW(commands.addStudent(Student(5, "Студент", 1)), std::invalid_argument);
    EXPECT_TRUE(commands.addStudent(Student(5, "Студент", 2)));
    EXPECT_TRUE(commands.addStudent(Student(6, "Студент", 2)));
    EXPECT_THROW(commands.addStudent(Student(7, "Студент", 2)), std::invalid_argument);
    EXPECT_TRUE(commands.addStudent(Student(7, "Студент", 3)));
    EXPECT_THROW(commands.addStudent(Student(8, "Студент", 3)), std::invalid_argument);

    EXPECT_TRUE(commands.updateStudent(Student(7, "Новое имя", 3)));
    EXPECT_THROW(commands.updateStudent(Student(7, "Студент", 2)), std::invalid_argument);
    EXPECT_EQ(students.find(7)->roomId(), 3);
    EXPECT_TRUE(commands.removeStudent(7));
    EXPECT_TRUE(commands.addStudent(Student(8, "Студент", 3)));
}

TEST_F(CampusTest, CannotReduceCapacityBelowOccupancy) {
    commands.addStudent(Student(1, "Иванов", 1));
    commands.addStudent(Student(2, "Петров", 1));
    EXPECT_THROW(commands.updateRoom(std::make_shared<LuxuryRoom>(1, 1, 101, 1)),
                 std::invalid_argument);
    EXPECT_EQ(rooms.find(1)->capacity(), 4);
    EXPECT_TRUE(commands.updateRoom(std::make_shared<ImprovedRoom>(1, 1, 101, 1)));
    EXPECT_EQ(rooms.find(1)->capacity(), 2);
}

TEST_F(CampusTest, PreventsDeletionOfReferencedRecords) {
    commands.addStudent(Student(1, "Иванов", 1));
    EXPECT_THROW(commands.removeRoom(1), std::invalid_argument);
    EXPECT_THROW(commands.removeDormitory(1), std::invalid_argument);
    EXPECT_NE(rooms.find(1), nullptr);
    EXPECT_NE(dormitories.find(1), nullptr);
    commands.updateStudent(Student(1, "Иванов", 0));
    EXPECT_TRUE(commands.removeRoom(1));
    EXPECT_TRUE(commands.removeRoom(2));
    EXPECT_TRUE(commands.removeDormitory(1));
}

TEST_F(CampusTest, SelectByFloor) {
    auto selected = queries.select(FloorCriterion(2));
    ASSERT_EQ(selected.size(), 2u);
    EXPECT_EQ(selected[0]->id(), 2);
    EXPECT_EQ(selected[1]->id(), 3);
    EXPECT_TRUE(queries.select(FloorCriterion(3)).empty());
}

TEST_F(CampusTest, SelectByDormitory) {
    auto selected = queries.select(DormitoryCriterion(2));
    ASSERT_EQ(selected.size(), 2u);
    EXPECT_EQ(selected[0]->id(), 3);
    EXPECT_EQ(selected[1]->id(), 4);
    EXPECT_EQ(queries.count(DormitoryCriterion(1)), 2u);
}

TEST_F(CampusTest, CountSumAndAverage) {
    EXPECT_EQ(queries.count(AllRoomsCriterion()), 4u);
    EXPECT_DOUBLE_EQ(queries.totalPrice(AllRoomsCriterion()), 7500.0);
    EXPECT_DOUBLE_EQ(queries.averagePrice(AllRoomsCriterion()), 1875.0);
    EXPECT_EQ(queries.count(FloorCriterion(2)), 2u);
    EXPECT_DOUBLE_EQ(queries.totalPrice(FloorCriterion(2)), 5500.0);
    EXPECT_DOUBLE_EQ(queries.averagePrice(DormitoryCriterion(1)), 1500.0);
}

TEST_F(CampusTest, TopRoomsByPrice) {
    auto top = queries.top(3, AllRoomsCriterion());
    ASSERT_EQ(top.size(), 3u);
    EXPECT_EQ(top[0]->id(), 3);
    EXPECT_EQ(top[1]->id(), 2);
    EXPECT_EQ(top[2]->id(), 1);
    EXPECT_TRUE(queries.top(0, AllRoomsCriterion()).empty());

    top = queries.top(10, FloorCriterion(1));
    ASSERT_EQ(top.size(), 2u);
    EXPECT_EQ(top[0]->id(), 1);
    EXPECT_EQ(top[1]->id(), 4);
}

TEST_F(CampusTest, EmptySelectionAndEmptyRepository) {
    EXPECT_EQ(queries.count(FloorCriterion(99)), 0u);
    EXPECT_DOUBLE_EQ(queries.totalPrice(FloorCriterion(99)), 0.0);
    EXPECT_DOUBLE_EQ(queries.averagePrice(FloorCriterion(99)), 0.0);
    EXPECT_TRUE(queries.top(2, FloorCriterion(99)).empty());
    EXPECT_EQ(commands.removeRooms(FloorCriterion(99)), 0u);

    EXPECT_EQ(commands.removeRooms(AllRoomsCriterion()), 4u);
    EXPECT_TRUE(queries.select(AllRoomsCriterion()).empty());
    EXPECT_DOUBLE_EQ(queries.averagePrice(AllRoomsCriterion()), 0.0);
}

TEST_F(CampusTest, RemoveRoomsByCriterion) {
    EXPECT_EQ(commands.removeRooms(FloorCriterion(2)), 2u);
    EXPECT_EQ(rooms.find(2), nullptr);
    EXPECT_EQ(rooms.find(3), nullptr);
    EXPECT_EQ(queries.count(AllRoomsCriterion()), 2u);
    EXPECT_EQ(commands.removeRooms(DormitoryCriterion(2)), 1u);
    EXPECT_NE(rooms.find(1), nullptr);
}

TEST_F(CampusTest, BulkRemovalPreservesAllRoomsOnFailure) {
    commands.addStudent(Student(1, "Иванов", 3));
    EXPECT_THROW(commands.removeRooms(FloorCriterion(2)), std::invalid_argument);
    EXPECT_NE(rooms.find(2), nullptr);
    EXPECT_NE(rooms.find(3), nullptr);
    EXPECT_EQ(queries.count(AllRoomsCriterion()), 4u);
}

class TestRoom : public Room
{
public:
    TestRoom(int id, int dormitory_id, int number, int floor)
        : Room(id, dormitory_id, number, floor) {}

    std::string_view type() const override { return "Test"; }
    int capacity() const override { return 3; }
    double monthlyPrice() const override { return 5000.0; }
};

class PriceCriterion : public Criterion
{
public:
    bool matches(const Room& room) const override
    {
        return room.monthlyPrice() >= 3000.0;
    }
};

TEST_F(CampusTest, SupportsNewRoomTypeAndCriterion) {
    EXPECT_TRUE(commands.addRoom(std::make_shared<TestRoom>(5, 2, 301, 3)));
    auto selected = queries.select(PriceCriterion());
    ASSERT_EQ(selected.size(), 2u);
    EXPECT_EQ(queries.count(PriceCriterion()), 2u);
    EXPECT_DOUBLE_EQ(queries.totalPrice(PriceCriterion()), 8500.0);
    auto top = queries.top(1, PriceCriterion());
    ASSERT_EQ(top.size(), 1u);
    EXPECT_EQ(top[0]->id(), 5);
    EXPECT_EQ(commands.removeRooms(PriceCriterion()), 2u);
    EXPECT_EQ(rooms.find(5), nullptr);
}
