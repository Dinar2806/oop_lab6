#pragma once
#include <iosfwd>
#include <string_view>

class Room
{
private:
    int id_;
    int dormitory_id_;
    int number_;
    int floor_;

protected:
    Room(int id, int dormitory_id, int number, int floor);

public:
    virtual ~Room() = default;

    int id() const;
    int dormitoryId() const;
    int number() const;
    int floor() const;

    virtual std::string_view type() const = 0;
    virtual int capacity() const = 0;
    virtual double monthlyPrice() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Room& room);
};

class StandardRoom : public Room
{
public:
    StandardRoom(int id, int dormitory_id, int number, int floor);

    std::string_view type() const override;
    int capacity() const override;
    double monthlyPrice() const override;
};

class ImprovedRoom : public Room
{
public:
    ImprovedRoom(int id, int dormitory_id, int number, int floor);

    std::string_view type() const override;
    int capacity() const override;
    double monthlyPrice() const override;
};

class LuxuryRoom : public Room
{
public:
    LuxuryRoom(int id, int dormitory_id, int number, int floor);

    std::string_view type() const override;
    int capacity() const override;
    double monthlyPrice() const override;
};
