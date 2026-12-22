#pragma once
#include <iosfwd>
#include <string>

class Student
{
private:
    int id_;
    std::string name_;
    int room_id_;

public:
    Student(int id, std::string name, int room_id);

    int id() const;
    const std::string& name() const;
    int roomId() const;

    friend std::ostream& operator<<(std::ostream& os, const Student& student);
};
