#include "room_queries.h"
#include "criterion.h"
#include "room.h"
#include <algorithm>
#include <iterator>
#include <numeric>

RoomQueries::RoomQueries(const ReadRepository<Room>& rooms) : rooms_(rooms) {}

std::vector<std::shared_ptr<const Room>> RoomQueries::select(const Criterion& criterion) const
{
    auto rooms = rooms_.all();
    std::vector<std::shared_ptr<const Room>> result;
    std::copy_if(rooms.begin(), rooms.end(), std::back_inserter(result),
                 [&](const auto& room) { return criterion.matches(*room); });
    return result;
}

std::size_t RoomQueries::count(const Criterion& criterion) const
{
    auto rooms = rooms_.all();
    return std::count_if(rooms.begin(), rooms.end(),
                         [&](const auto& room) { return criterion.matches(*room); });
}

double RoomQueries::totalPrice(const Criterion& criterion) const
{
    auto rooms = select(criterion);
    return std::accumulate(rooms.begin(), rooms.end(), 0.0,
                           [](double sum, const auto& room) { return sum + room->monthlyPrice(); });
}

double RoomQueries::averagePrice(const Criterion& criterion) const
{
    auto rooms = select(criterion);
    if (rooms.empty()) return 0.0;

    double sum = std::accumulate(rooms.begin(), rooms.end(), 0.0,
                                 [](double total, const auto& room) { return total + room->monthlyPrice(); });
    return sum / rooms.size();
}

std::vector<std::shared_ptr<const Room>> RoomQueries::top(std::size_t n, const Criterion& criterion) const
{
    auto rooms = select(criterion);
    n = std::min(n, rooms.size());
    std::partial_sort(rooms.begin(), rooms.begin() + n, rooms.end(), [](const auto& left, const auto& right)
    {
        if (left->monthlyPrice() == right->monthlyPrice()) return left->id() < right->id();
        return left->monthlyPrice() > right->monthlyPrice();
    });
    rooms.resize(n);
    return rooms;
}
