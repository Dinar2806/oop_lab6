#pragma once
#include "criterion.h"

class FloorCriterion : public Criterion
{
private:
    int floor_;

public:
    explicit FloorCriterion(int floor);
    bool matches(const Room& room) const override;
};

class DormitoryCriterion : public Criterion
{
private:
    int dormitory_id_;

public:
    explicit DormitoryCriterion(int dormitory_id);
    bool matches(const Room& room) const override;
};

class AllRoomsCriterion : public Criterion
{
public:
    bool matches(const Room& room) const override;
};
