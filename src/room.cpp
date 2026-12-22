#include "room.h"
#include <ostream>
#include <stdexcept>

Room::Room(int id, int dormitory_id, int number, int floor)
    : id_(id), dormitory_id_(dormitory_id), number_(number), floor_(floor)
{
    if (id_ <= 0 || dormitory_id_ <= 0 || number_ <= 0 || floor_ <= 0)
    {
        throw std::invalid_argument("ID, номер и этаж должны быть положительными");
    }
}

int Room::id() const
{
    return id_;
}

int Room::dormitoryId() const
{
    return dormitory_id_;
}

int Room::number() const
{
    return number_;
}

int Room::floor() const
{
    return floor_;
}

std::ostream& operator<<(std::ostream& os, const Room& room)
{
    return os << room.id_ << " | " << room.type()
              << " | Общежитие: " << room.dormitory_id_
              << " | Номер: " << room.number_
              << " | Этаж: " << room.floor_
              << " | Мест: " << room.capacity()
              << " | Плата за комнату: " << room.monthlyPrice() << " руб./мес.";
}

StandardRoom::StandardRoom(int id, int dormitory_id, int number, int floor)
    : Room(id, dormitory_id, number, floor) {}

std::string_view StandardRoom::type() const
{
    return "Стандартная";
}

int StandardRoom::capacity() const
{
    return 4;
}

double StandardRoom::monthlyPrice() const
{
    return 1000.0;
}

ImprovedRoom::ImprovedRoom(int id, int dormitory_id, int number, int floor)
    : Room(id, dormitory_id, number, floor) {}

std::string_view ImprovedRoom::type() const
{
    return "Улучшенная";
}

int ImprovedRoom::capacity() const
{
    return 2;
}

double ImprovedRoom::monthlyPrice() const
{
    return 2000.0;
}

LuxuryRoom::LuxuryRoom(int id, int dormitory_id, int number, int floor)
    : Room(id, dormitory_id, number, floor) {}

std::string_view LuxuryRoom::type() const
{
    return "Люкс";
}

int LuxuryRoom::capacity() const
{
    return 1;
}

double LuxuryRoom::monthlyPrice() const
{
    return 3500.0;
}
