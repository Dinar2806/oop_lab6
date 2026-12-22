#pragma once

class Room;

class Criterion
{
public:
    virtual ~Criterion() = default;
    virtual bool matches(const Room& room) const = 0;
};
