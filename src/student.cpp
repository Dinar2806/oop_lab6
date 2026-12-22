#include "student.h"
#include <ostream>
#include <stdexcept>
#include <utility>

Student::Student(int id, std::string name, int room_id)
    : id_(id), name_(std::move(name)), room_id_(room_id)
{
    if (id_ <= 0 || name_.empty() || room_id_ < 0)
    {
        throw std::invalid_argument("Укажите положительный ID, имя и ID комнаты >= 0");
    }
}

int Student::id() const
{
    return id_;
}

const std::string& Student::name() const
{
    return name_;
}

int Student::roomId() const
{
    return room_id_;
}

std::ostream& operator<<(std::ostream& os, const Student& student)
{
    os << student.id_ << ' ' << student.name_ << " | Комната: ";
    if (student.room_id_ == 0) return os << "не заселён";
    return os << student.room_id_;
}
