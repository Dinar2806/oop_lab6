#include "room_criterion.h"
#include "room.h"
#include <stdexcept>

FloorCriterion::FloorCriterion(int floor) : floor_(floor)
{
    if (floor_ <= 0) throw std::invalid_argument("Этаж должен быть положительным");
}

bool FloorCriterion::matches(const Room& room) const
{
    return room.floor() == floor_;
}

DormitoryCriterion::DormitoryCriterion(int dormitory_id) : dormitory_id_(dormitory_id)
{
    if (dormitory_id_ <= 0) throw std::invalid_argument("ID общежития должен быть положительным");
}

bool DormitoryCriterion::matches(const Room& room) const
{
    return room.dormitoryId() == dormitory_id_;
}

bool AllRoomsCriterion::matches(const Room&) const
{
    return true;
}
