#pragma once
#include "repository.h"
#include <cstddef>

class Room;
class Criterion;

class RoomQueries
{
private:
    const ReadRepository<Room>& rooms_;

public:
    explicit RoomQueries(const ReadRepository<Room>& rooms);

    std::vector<std::shared_ptr<const Room>> select(const Criterion& criterion) const;
    std::size_t count(const Criterion& criterion) const;
    double totalPrice(const Criterion& criterion) const;
    double averagePrice(const Criterion& criterion) const;
    std::vector<std::shared_ptr<const Room>> top(std::size_t n, const Criterion& criterion) const;
};
