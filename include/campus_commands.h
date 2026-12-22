#pragma once
#include "dormitory.h"
#include "repository.h"
#include "room.h"
#include "student.h"
#include <cstddef>

class Criterion;

class CampusCommands
{
private:
    Repository<Student>& students_;
    Repository<Room>& rooms_;
    Repository<Dormitory>& dormitories_;

    std::size_t occupiedPlaces(int room_id, int except_student_id = 0) const;
    void validateStudent(const Student& student) const;
    void validateRoom(const Room& room) const;

public:
    CampusCommands(Repository<Student>& students, Repository<Room>& rooms,
                   Repository<Dormitory>& dormitories);

    bool addStudent(Student student);
    bool updateStudent(Student student);
    bool removeStudent(int id);

    bool addRoom(std::shared_ptr<const Room> room);
    bool updateRoom(std::shared_ptr<const Room> room);
    bool removeRoom(int id);
    std::size_t removeRooms(const Criterion& criterion);

    bool addDormitory(Dormitory dormitory);
    bool updateDormitory(Dormitory dormitory);
    bool removeDormitory(int id);
};
